/**
 * @file
 * @brief Independent native image lifecycle and reentrant callback checks.
 */
#include "cnor/service.h"
#include "cnor/module/image.h"
#include "cnor/test/list.h"
#include "lh/core/bit/endian.h"
#include "lh/core/null.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Complete synthetic module image bytes (no dependencies).
 */
#ifndef IMAGE_BYTES
#    define IMAGE_BYTES (CNOR_MODULE_IMAGE_HEADER_BYTES + 8u)
#endif /* IMAGE_BYTES */

/**
 * @brief Native staging and callback fixture, independent of VFS.
 */
struct fixture
{
    /**
     * @brief Image whose lifecycle is under test.
     */
    cnor_module_image_t *image;
    /**
     * @brief Active runtime namespace.
     */
    cnor_module_runtime_t *runtime;
    /**
     * @brief Test staging descriptor.
     */
    const cnor_module_image_backend_t *backend;
    /**
     * @brief Complete borrowed source bytes.
     */
    lh_u8_t bytes[IMAGE_BYTES];
    /**
     * @brief Attempted stage, start, stop and release counters.
     */
    unsigned stages;
    /**
     * @brief Start callback count.
     */
    unsigned starts;
    /**
     * @brief Stop callback count.
     */
    unsigned stops;
    /**
     * @brief Release callback count.
     */
    unsigned releases;
    /**
     * @brief Reentry probes and unexpected outcomes.
     */
    unsigned probes;
    /**
     * @brief Number of unexpected reentrant return statuses.
     */
    unsigned wrong;
    /**
     * @brief Prevent infinite recursion in this negative test.
     */
    lh_bool_t probing;
    /**
     * @brief Enable reentrant callback probes.
     */
    lh_bool_t reenter;
    /**
     * @brief Return a missing start callback after staging.
     */
    lh_bool_t bad_callback;
    /**
     * @brief Refuse activation.
     */
    lh_bool_t fail_start;
    /**
     * @brief Refuse native release, retaining staged ownership.
     */
    lh_bool_t fail_release;
};

/**
 * @brief Attempt both prohibited operations during a callback.
 * @param[in,out] f Fixture state.
 */
static void
probe(struct fixture *f)
{
    if (!f->reenter || f->probing)
    {
        return;
    }
    f->probing = lh_bool_true;
    ++f->probes;
    if (cnor_module_image_unload(f->image) != CNOR_BUSY)
    {
        ++f->wrong;
    }
    if (cnor_module_image_load(f->image, f->runtime, f->bytes, sizeof(f->bytes), f->backend, f) !=
        CNOR_BUSY)
    {
        ++f->wrong;
    }
    f->probing = lh_bool_false;
}

/**
 * @brief Record attempted activation.
 * @param[in,out] context Fixture state.
 * @param[in] boot Valid boot information.
 * @return CNOR_OK or injected start failure.
 */
static cnor_status_t
start(void *context, const cnor_boot_info_t *boot)
{
    struct fixture *f = context;
    ++f->starts;
    probe(f);
    return boot && !f->fail_start ? CNOR_OK : CNOR_START_FAILED;
}

/**
 * @brief Record shutdown.
 * @param[in,out] context Fixture state.
 */
static void
stop(void *context)
{
    struct fixture *f = context;
    ++f->stops;
    probe(f);
}

/**
 * @brief Stage the checked fixture without running machine instructions.
 * @param[in,out] context Fixture state.
 * @param[in] view Validated image.
 * @param[out] start_fn Typed start callback.
 * @param[out] stop_fn Typed stop callback.
 * @return true on successful mock staging.
 */
static lh_bool_t
stage(void *context, const cnor_module_image_view_t *view, cnor_module_start_fn_t *start_fn,
      cnor_module_stop_fn_t *stop_fn)
{
    struct fixture *f = context;
    ++f->stages;
    probe(f);
    *start_fn = f->bad_callback ? lh_null : start;
    *stop_fn = stop;
    return view->id == 1 && view->payload_size == 8;
}

/**
 * @brief Count and optionally refuse native release.
 * @param[in,out] context Fixture state.
 * @return true after release.
 */
static lh_bool_t
release(void *context)
{
    struct fixture *f = context;
    ++f->releases;
    probe(f);
    return !f->fail_release;
}

/**
 * @brief Build a valid pointer-free synthetic CNM file.
 * @param[out] bytes Zero-initialized complete fixture.
 */
static void
make_image(lh_u8_t *bytes)
{
    lh_bit_pack_le32(CNOR_MODULE_IMAGE_MAGIC, bytes);
    lh_bit_pack_le32(CNOR_MODULE_IMAGE_FORMAT, bytes + CNOR_MODULE_IMAGE_FORMAT_OFFSET);
    lh_bit_pack_le32(CNOR_MODULE_VERSION, bytes + CNOR_MODULE_IMAGE_ABI_OFFSET);
    lh_bit_pack_le32(40, bytes + CNOR_MODULE_IMAGE_MACHINE_OFFSET);
    lh_bit_pack_le32(1, bytes + CNOR_MODULE_IMAGE_ID_OFFSET);
    lh_bit_pack_le32(8, bytes + CNOR_MODULE_IMAGE_PAYLOAD_OFFSET);
    lh_bit_pack_le32(4, bytes + CNOR_MODULE_IMAGE_STOP_OFFSET);
}

/**
 * @brief Verify the abstract model's CNOR adapter through the public native image API.
 * @param[in,out] test Running test; name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_memory_range_t memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    cnor_boot_info_t boot = {CNOR_BOOT_VERSION, &memory, 1, lh_null};
    const cnor_service_t *services[2];
    cnor_module_runtime_t runtime;
    cnor_module_image_t image = {0};
    struct fixture f = {0};
    cnor_module_image_backend_t backend = {40, 4, stage, release, &f};
    f.image = &image;
    f.runtime = &runtime;
    f.backend = &backend;
    make_image(f.bytes);
    lh_test_require(test, cnor_module_runtime_init(&runtime, services, 2, &boot));
    if (!strcmp(selected, "reentry"))
    {
        f.reenter = lh_bool_true;
        lh_test_require(test, cnor_module_image_load(&image, &runtime, f.bytes, sizeof(f.bytes),
                                                     &backend, &f) == CNOR_OK);
        lh_test_require(test, f.probes == 2 && !f.wrong && f.stages == 1 && f.starts == 1);
        lh_test_require(test, image.prepared && !image.busy && image.entry.owner == &runtime);
        lh_test_require(test, cnor_module_image_unload(&image) == CNOR_OK);
        lh_test_require(test, f.probes == 4 && !f.wrong && f.stops == 1 && f.releases == 1);
    }
    else if (!strcmp(selected, "invalid_callback_retry") || !strcmp(selected, "start_retry"))
    {
        f.bad_callback = !strcmp(selected, "invalid_callback_retry");
        f.fail_start = !strcmp(selected, "start_retry");
        f.fail_release = lh_bool_true;
        lh_test_require(test, cnor_module_image_load(&image, &runtime, f.bytes, sizeof(f.bytes),
                                                     &backend, &f) == CNOR_RELEASE_FAILED);
        lh_test_require(test, image.prepared && image.self == &image && !image.busy &&
                                  !image.entry.owner && !runtime.registry.count && f.stages == 1 &&
                                  f.releases == 1 && f.starts == (f.fail_start ? 1u : 0u));
        f.fail_release = lh_bool_false;
        lh_test_require(test, cnor_module_image_unload(&image) == CNOR_OK);
        lh_test_require(test, f.releases == 2 && !f.stops);
    }
    else
    {
        lh_test_require(test, cnor_module_image_load(&image, &runtime, f.bytes, sizeof(f.bytes),
                                                     &backend, &f) == CNOR_OK);
        cnor_service_lease_t lease = {0};
        lh_test_require(test, cnor_module_runtime_acquire(&runtime, 1, &lease));
        lh_test_require(test, cnor_module_image_unload(&image) == CNOR_BUSY && !f.releases &&
                                  !f.stops && image.prepared && !image.busy);
        lh_test_require(test, cnor_module_runtime_release(&runtime, &lease));
        lh_test_require(test, cnor_module_image_unload(&image) == CNOR_OK);
        lh_test_require(test, f.stops == 1 && f.releases == 1);
    }
    lh_test_require(test, !image.prepared && !image.self && !image.busy && !image.entry.owner &&
                              !runtime.registry.count &&
                              !cnor_service_ref_count(&runtime.registry, 0));
    lh_test_require(test, cnor_module_image_unload(&image) == CNOR_INVALID);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("module.image", "reentry", run_case),
    lh_test_entry_initializer("module.image", "invalid_callback_retry", run_case),
    lh_test_entry_initializer("module.image", "start_retry", run_case),
    lh_test_entry_initializer("module.image", "lease", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
