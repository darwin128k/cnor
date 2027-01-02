/**
 * @file
 * @brief Hosted module activation, lease and native image lifecycle regressions.
 */
#include "cnor/sys/module/image/file.h"
#include "cnor/module/image/parse.h"
#include "cnor/sys/module/image/signed/file.h"
#include "cnor/module/image/signed/format.h"
#include "cnor/service.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/extent.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Writable fixture state for lifecycle callback effects.
 */
struct state
{
    /**
     * @brief Successful start count.
     */
    unsigned starts;
    /**
     * @brief Stop count.
     */
    unsigned stops;
    /**
     * @brief Inject a callback failure.
     */
    lh_bool_t fail;
    /**
     * @brief Optional namespace to test callback reentry.
     */
    cnor_module_runtime_t *runtime;
};
/**
 * @brief Alias for one test module context.
 */
typedef struct state state_t;

/**
 * @brief Independent staging peer with failure injection.
 */
struct backend_state
{
    /**
     * @brief Number of stage calls.
     */
    unsigned stages;
    /**
     * @brief Number of release calls.
     */
    unsigned releases;
    /**
     * @brief Inject a stage failure without retaining ownership.
     */
    lh_bool_t fail_stage;
    /**
     * @brief Inject a retryable release failure.
     */
    lh_bool_t fail_release;
    /**
     * @brief Return a wrong callback descriptor after staging.
     */
    lh_bool_t bad_callback;
};
/**
 * @brief Alias for one fake native backend state.
 */
typedef struct backend_state backend_state_t;

/**
 * @brief Test start that also checks provisional entries cannot be acquired.
 * @param[in,out] context Test callback state.
 * @param[in] boot Borrowed boot contract.
 * @return CNOR_OK on valid start.
 */
static cnor_status_t
start(void *context, const cnor_boot_info_t *boot)
{
    state_t *state = context;
    if (!boot || state->fail)
    {
        return CNOR_START_FAILED;
    }
    if (state->runtime)
    {
        cnor_service_lease_t lease = {0};
        if (cnor_module_runtime_acquire(state->runtime, 2, &lease))
        {
            return CNOR_START_FAILED;
        }
    }
    ++state->starts;
    return CNOR_OK;
}

/**
 * @brief Record exactly one module stop.
 * @param[in,out] context Test callback state.
 */
static void
stop(void *context)
{
    ++((state_t *)context)->stops;
}

/**
 * @brief Fake staging endpoint receives only a validated view.
 * @param[in,out] context Test backend state.
 * @param[in] view Validated image.
 * @param[out] start_fn Typed start result.
 * @param[out] stop_fn Typed stop result.
 * @return true on valid successful staging.
 */
static lh_bool_t
stage(void *context, const cnor_module_image_view_t *view, cnor_module_start_fn_t *start_fn,
      cnor_module_stop_fn_t *stop_fn)
{
    backend_state_t *backend = context;
    ++backend->stages;
    if (backend->fail_stage || view->payload_size != 8 || view->payload[0] != 0x5a)
    {
        return false;
    }
    *start_fn = backend->bad_callback ? NULL : start;
    *stop_fn = view->stop == UINT32_MAX ? NULL : stop;
    return true;
}

/**
 * @brief Simulate release success or a temporary backend failure.
 * @param[in,out] context Test backend.
 * @return true when released.
 */
static lh_bool_t
release(void *context)
{
    backend_state_t *backend = context;
    ++backend->releases;
    return !backend->fail_release;
}

/**
 * @brief Encode one little-endian fixture word.
 * @param[out] data Four destination bytes.
 * @param[in] value Test value.
 */
static void
put32(lh_u8_t *data, lh_u32_t value)
{
    for (unsigned i = 0; i < 4; ++i)
    {
        data[i] = (lh_u8_t)(value >> (i * 8u));
    }
}

/**
 * @brief Prepare a small pointer-free module with one static dependency.
 * @param[out] bytes Writable 48-byte fixture.
 */
static void
fixture(lh_u8_t *bytes)
{
    memset(bytes, 0, 48);
    put32(bytes, 0x524f4e43);
    put32(bytes + 4, 1);
    put32(bytes + 8, 1);
    put32(bytes + 12, 40);
    put32(bytes + 16, 2);
    put32(bytes + 20, 1);
    put32(bytes + 24, 8);
    put32(bytes + 28, 0);
    put32(bytes + 32, 4);
    put32(bytes + 36, 1);
    bytes[40] = 0x5a;
}

/**
 * @brief Size of the version-two fixture with one import and one export.
 */
#ifndef BOUND_BYTES
#    define BOUND_BYTES                                                                            \
        (CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES + 2u * CNOR_MODULE_IMAGE_CAP_BYTES + 8u)

#endif /* BOUND_BYTES */

/**
 * @brief Construct a canonical image with capability declarations but no module ID dependency.
 * @param[out] data Complete fixture buffer.
 */
static void
bound_fixture(lh_u8_t *data)
{
    lh_u8_t prior[48];
    fixture(prior);
    memset(data, 0, BOUND_BYTES);
    memcpy(data, prior, CNOR_MODULE_IMAGE_HEADER_BYTES);
    put32(data + CNOR_MODULE_IMAGE_FORMAT_OFFSET, CNOR_MODULE_IMAGE_BOUND_FORMAT);
    put32(data + CNOR_MODULE_IMAGE_REQUIRES_OFFSET, 0);
    put32(data + CNOR_MODULE_IMAGE_IMPORT_COUNT_OFFSET, 1);
    put32(data + CNOR_MODULE_IMAGE_EXPORT_COUNT_OFFSET, 1);
    lh_u8_t *record = data + CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES;
    put32(record, 1);
    put32(record + CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET, 3);
    memcpy(record + CNOR_MODULE_IMAGE_CAP_NAME_OFFSET, "test.input", sizeof("test.input"));
    record += CNOR_MODULE_IMAGE_CAP_BYTES;
    put32(record, 2);
    put32(record + CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET, 4);
    memcpy(record + CNOR_MODULE_IMAGE_CAP_NAME_OFFSET, "test.result", sizeof("test.result"));
    memcpy(record + CNOR_MODULE_IMAGE_CAP_BYTES, prior + 40, 8);
}

/**
 * @brief Exercise exact capability matching and transactional runtime binding.
 * @param[in,out] test Running test.
 * @param[in] selector Test case name.
 * @param[in,out] runtime Initialized namespace.
 * @param[in] base Static module descriptor.
 * @param[in,out] base_entry Detached base entry.
 * @param[in,out] image Detached native image.
 * @param[in] backend Fake staging peer.
 * @param[in,out] loaded_state Module callback counters.
 */
static void
bound_test(lh_test_t *test, const char *selector, cnor_module_runtime_t *runtime,
           const cnor_module_t *base, cnor_module_runtime_entry_t *base_entry,
           cnor_module_image_t *image, const cnor_module_image_backend_t *backend,
           state_t *loaded_state)
{
    unsigned input = 17, result = 42;
    cnor_service_capability_t provided = {"test.input", 3, &input};
    cnor_service_capability_t exported = {"test.result", 4, &result};
    cnor_module_import_t imports[2] = {{1, "test.input", 3}, {1, "missing", 1}};
    const void *interfaces[2] = {NULL, NULL};
    cnor_module_bindings_t base_plan = {NULL, 0, NULL, &provided, 1};
    cnor_module_bindings_t plan = {imports, 1, interfaces, &exported, 1};
    lh_u8_t data[BOUND_BYTES];
    bound_fixture(data);
    cnor_module_image_view_t view;
    lh_test_require(test, cnor_module_image_parse(data, sizeof(data), 40, 4, &view));
    lh_test_require(test, cnor_module_image_matches(&view, &plan));
    if (!strcmp(selector, "bound_parse"))
    {
        for (lh_usize_t size = 0; size < sizeof(data); ++size)
        {
            lh_test_require(test, !cnor_module_image_parse(data, size, 40, 4, &view));
        }
        put32(data + CNOR_MODULE_IMAGE_IMPORT_COUNT_OFFSET, UINT32_MAX);
        lh_test_require(test, !cnor_module_image_parse(data, sizeof(data), 40, 4, &view));
        bound_fixture(data);
        data[CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES + CNOR_MODULE_IMAGE_CAP_BYTES - 1u] = 1;
        lh_test_require(test, !cnor_module_image_parse(data, sizeof(data), 40, 4, &view));
        bound_fixture(data);
        put32(data + CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES, 2);
        lh_test_require(test, !cnor_module_image_parse(data, sizeof(data), 40, 4, &view));
        bound_fixture(data);
        put32(data + CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES + CNOR_MODULE_IMAGE_CAP_BYTES, 1);
        lh_test_require(test, !cnor_module_image_parse(data, sizeof(data), 40, 4, &view));
        bound_fixture(data);
        put32(data + CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES + CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET,
              0);
        lh_test_require(test, !cnor_module_image_parse(data, sizeof(data), 40, 4, &view));
        return;
    }
    lh_test_require(test, cnor_module_runtime_start_bound(runtime, base_entry, base, &base_plan) ==
                              CNOR_OK);
    if (!strcmp(selector, "bound_mismatch"))
    {
        imports[0].version = 2;
        lh_test_require(test,
                        cnor_module_image_load_bound(image, runtime, data, sizeof(data), backend,
                                                     loaded_state, &plan) == CNOR_INVALID);
        imports[0].version = 3;
        exported.version = 9;
        lh_test_require(test,
                        cnor_module_image_load_bound(image, runtime, data, sizeof(data), backend,
                                                     loaded_state, &plan) == CNOR_INVALID);
        lh_test_require(test, cnor_module_image_load(image, runtime, data, sizeof(data), backend,
                                                     loaded_state) == CNOR_INVALID);
        lh_test_require(test,
                        !((backend_state_t *)backend->context)->stages && !loaded_state->starts);
    }
    else if (!strcmp(selector, "bound_missing"))
    {
        /* Alter consumer declarations instead of immutable already-published metadata. */
        put32(data + CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES + CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET,
              2);
        imports[0].version = 2;
        lh_test_require(test,
                        cnor_module_image_load_bound(image, runtime, data, sizeof(data), backend,
                                                     loaded_state, &plan) == CNOR_DEPENDENCY);
        lh_test_require(test, !image->prepared && !interfaces[0] && !loaded_state->starts &&
                                  !cnor_service_ref_count(&runtime->registry, 0));
    }
    else if (!strcmp(selector, "bound_invalid"))
    {
        cnor_module_t consumer = {CNOR_MODULE_VERSION, 2, NULL, 0, start, stop, loaded_state};
        cnor_module_runtime_entry_t consumer_entry = {0};
        imports[1] = imports[0];
        plan.import_count = 2;
        lh_test_require(test, cnor_module_runtime_start_bound(runtime, &consumer_entry, &consumer,
                                                              &plan) == CNOR_INVALID);
        plan.import_count = 1;
        imports[0].provider = 2;
        lh_test_require(test, cnor_module_runtime_start_bound(runtime, &consumer_entry, &consumer,
                                                              &plan) == CNOR_INVALID);
        imports[0].provider = 1;
        exported.contract = CNOR_MODULE_RUNTIME_CONTRACT;
        lh_test_require(test, cnor_module_runtime_start_bound(runtime, &consumer_entry, &consumer,
                                                              &plan) == CNOR_INVALID);
        exported.contract = "test.result";
        interfaces[0] = &input;
        lh_test_require(test, cnor_module_runtime_start_bound(runtime, &consumer_entry, &consumer,
                                                              &plan) == CNOR_INVALID &&
                                  interfaces[0] == &input);
        interfaces[0] = NULL;
        lh_test_require(test, !loaded_state->starts &&
                                  !cnor_service_ref_count(&runtime->registry, 0) &&
                                  !consumer_entry.owner);
    }
    else if (!strcmp(selector, "bound_rollback"))
    {
        cnor_module_t consumer = {CNOR_MODULE_VERSION, 2, NULL, 0, start, stop, loaded_state};
        cnor_module_runtime_entry_t consumer_entry = {0};
        plan.import_count = 2;
        lh_test_require(test, cnor_module_runtime_start_bound(runtime, &consumer_entry, &consumer,
                                                              &plan) == CNOR_DEPENDENCY);
        lh_test_require(test, !interfaces[0] && !interfaces[1] &&
                                  !cnor_service_ref_count(&runtime->registry, 0));
        plan.import_count = 1;
        loaded_state->fail = true;
        lh_test_require(test,
                        cnor_module_image_load_bound(image, runtime, data, sizeof(data), backend,
                                                     loaded_state, &plan) == CNOR_START_FAILED);
        lh_test_require(test, !image->prepared && !interfaces[0] &&
                                  !cnor_service_ref_count(&runtime->registry, 0) &&
                                  runtime->registry.count == 1 && !loaded_state->starts);
    }
    else
    {
        lh_test_require(test,
                        cnor_module_image_load_bound(image, runtime, data, sizeof(data), backend,
                                                     loaded_state, &plan) == CNOR_OK);
        lh_test_require(test, interfaces[0] == &input && loaded_state->starts == 1);
        memset(data, 0, sizeof(data));
        lh_test_require(test, cnor_module_runtime_stop(base_entry) == CNOR_BUSY);
        cnor_service_lease_t lease = {0};
        lh_test_require(test,
                        cnor_module_runtime_acquire_service(runtime, 2, "test.result", 3, &lease) ==
                            CNOR_SERVICE_NO_CAPABILITY);
        lh_test_require(test, cnor_module_runtime_acquire_service(runtime, 2, "test.result", 4,
                                                                  &lease) == CNOR_SERVICE_OK);
        lh_test_require(test, cnor_service_interface(&lease) == &result);
        lh_test_require(test, cnor_module_image_unload(image) == CNOR_BUSY);
        lh_test_require(test, cnor_module_runtime_release(runtime, &lease));
        /* A static module imports the dynamically loaded provider using the same API. */
        cnor_module_t consumer = {CNOR_MODULE_VERSION, 3, NULL, 0, start, stop, loaded_state};
        cnor_module_import_t required = {2, "test.result", 4};
        const void *value = NULL;
        cnor_module_bindings_t consumer_plan = {&required, 1, &value, NULL, 0};
        cnor_module_runtime_entry_t consumer_entry = {0};
        lh_test_require(test, cnor_module_runtime_start_bound(runtime, &consumer_entry, &consumer,
                                                              &consumer_plan) == CNOR_OK &&
                                  value == &result);
        lh_test_require(test, cnor_module_image_unload(image) == CNOR_BUSY);
        lh_test_require(test, cnor_module_runtime_stop(&consumer_entry) == CNOR_OK && !value);
        lh_test_require(test, cnor_module_image_unload(image) == CNOR_OK && !interfaces[0]);
    }
    lh_test_require(test, cnor_module_runtime_stop(base_entry) == CNOR_OK &&
                              !runtime->registry.count &&
                              !cnor_service_ref_count(&runtime->registry, 0));
}

/**
 * @brief Size of the test signed envelope.
 */
#ifndef SIGNED_BYTES
#    define SIGNED_BYTES                                                                           \
        (CNOR_MODULE_SIGNED_HEADER_BYTES + 48u + CNOR_MODULE_ED25519_SIGNATURE_BYTES)

#endif /* SIGNED_BYTES */

/**
 * @brief Mock signature policy state for ordering tests only.
 * Real signature verification is exercised by the optional Ed25519 adapter.
 */
struct signed_peer
{
    /**
     * @brief Canonical envelope bytes expected by the fixture.
     */
    const lh_u8_t *expected;
    /**
     * @brief Number of verification calls.
     */
    unsigned calls;
    /**
     * @brief Explicit policy refusal.
     */
    lh_bool_t deny;
};
/**
 * @brief Alias for one simulated verifier.
 */
typedef struct signed_peer signed_peer_t;

/**
 * @brief Build an envelope with a canonical noncryptographic test signature.
 * @param[out] data Complete fixture buffer.
 */
static void
signed_fixture(lh_u8_t *data)
{
    memset(data, 0x7b, SIGNED_BYTES);
    put32(data, CNOR_MODULE_SIGNED_MAGIC);
    put32(data + CNOR_MODULE_SIGNED_VERSION_OFFSET, CNOR_MODULE_SIGNED_VERSION);
    put32(data + CNOR_MODULE_SIGNED_ALGORITHM_OFFSET, CNOR_MODULE_SIGNED_ED25519);
    put32(data + CNOR_MODULE_SIGNED_KEY_OFFSET, 7);
    put32(data + CNOR_MODULE_SIGNED_IMAGE_OFFSET, 48);
    put32(data + CNOR_MODULE_SIGNED_SIGNATURE_OFFSET, CNOR_MODULE_ED25519_SIGNATURE_BYTES);
    fixture(data + CNOR_MODULE_SIGNED_HEADER_BYTES);
}

/**
 * @brief Require every header, image and signature byte to match the test fixture.
 * @param[in,out] context Mock verifier state.
 * @param[in] algorithm Requested algorithm.
 * @param[in] key Requested key.
 * @param[in] message Complete signed prefix.
 * @param[in] message_size Prefix length.
 * @param[in] signature Detached signature bytes.
 * @param[in] signature_size Signature length.
 * @return true only for the unchanged fixture and permitted policy.
 */
static lh_bool_t
verify_fixture(void *context, lh_u32_t algorithm, lh_u32_t key, const lh_u8_t *message,
               lh_usize_t message_size, const lh_u8_t *signature, lh_usize_t signature_size)
{
    signed_peer_t *peer = context;
    ++peer->calls;
    return !peer->deny && algorithm == CNOR_MODULE_SIGNED_ED25519 && key == 7 &&
           message_size == SIGNED_BYTES - CNOR_MODULE_ED25519_SIGNATURE_BYTES &&
           signature_size == CNOR_MODULE_ED25519_SIGNATURE_BYTES &&
           !memcmp(message, peer->expected, message_size) &&
           !memcmp(signature, peer->expected + message_size, signature_size);
}

/**
 * @brief Check authenticated entry ordering and source lifetime.
 * @param[in,out] test Running test.
 * @param[in] selector Test case name.
 * @param[in,out] runtime Initialized namespace.
 * @param[in] base Static prerequisite.
 * @param[in,out] base_entry Detached prerequisite entry.
 * @param[in,out] image Detached loaded image.
 * @param[in] backend Simulated staging backend.
 * @param[in,out] loaded_state Module callback counters.
 */
static void
signed_test(lh_test_t *test, const char *selector, cnor_module_runtime_t *runtime,
            const cnor_module_t *base, cnor_module_runtime_entry_t *base_entry,
            cnor_module_image_t *image, const cnor_module_image_backend_t *backend,
            state_t *loaded_state)
{
    lh_u8_t data[SIGNED_BYTES], expected[SIGNED_BYTES];
    signed_fixture(data);
    memcpy(expected, data, sizeof(data));
    signed_peer_t peer = {expected, 0, false};
    cnor_module_verifier_t verifier = {verify_fixture, &peer};
    backend_state_t *stage_state = backend->context;
    if (!strcmp(selector, "signed_malformed"))
    {
        for (lh_usize_t size = 0; size < sizeof(data); ++size)
        {
            lh_test_require(test, cnor_module_image_load_signed(image, runtime, data, size, backend,
                                                                loaded_state, NULL,
                                                                &verifier) == CNOR_AUTH_FAILED);
        }
        put32(data + CNOR_MODULE_SIGNED_IMAGE_OFFSET, UINT32_MAX);
        lh_test_require(test, cnor_module_image_load_signed(image, runtime, data, sizeof(data),
                                                            backend, loaded_state, NULL,
                                                            &verifier) == CNOR_AUTH_FAILED);
        signed_fixture(data);
        put32(data + CNOR_MODULE_SIGNED_SIGNATURE_OFFSET, UINT32_MAX);
        lh_test_require(test, cnor_module_image_load_signed(image, runtime, data, sizeof(data),
                                                            backend, loaded_state, NULL,
                                                            &verifier) == CNOR_AUTH_FAILED);
        signed_fixture(data);
        put32(data + CNOR_MODULE_SIGNED_KEY_OFFSET, 0);
        lh_test_require(test, cnor_module_image_load_signed(image, runtime, data, sizeof(data),
                                                            backend, loaded_state, NULL,
                                                            &verifier) == CNOR_AUTH_FAILED);
        lh_test_require(test, !peer.calls && !stage_state->stages);
        lh_test_require(test,
                        cnor_module_image_load_signed(image, runtime, data, sizeof(data), backend,
                                                      loaded_state, NULL, NULL) == CNOR_INVALID);
        return;
    }
    if (!strcmp(selector, "signed_tamper"))
    {
        /* Change the payload, key, algorithm and signature independently. */
        lh_usize_t offsets[] = {CNOR_MODULE_SIGNED_HEADER_BYTES + 40u,
                                CNOR_MODULE_SIGNED_KEY_OFFSET, CNOR_MODULE_SIGNED_ALGORITHM_OFFSET,
                                SIGNED_BYTES - 1u};
        for (lh_usize_t i = 0; i < sizeof(offsets) / sizeof(offsets[0]); ++i)
        {
            data[offsets[i]] ^= 2u;
            lh_test_require(test, cnor_module_image_load_signed(image, runtime, data, sizeof(data),
                                                                backend, loaded_state, NULL,
                                                                &verifier) == CNOR_AUTH_FAILED);
            data[offsets[i]] ^= 2u;
        }
        peer.deny = true;
        lh_test_require(test, cnor_module_image_load_signed(image, runtime, data, sizeof(data),
                                                            backend, loaded_state, NULL,
                                                            &verifier) == CNOR_AUTH_FAILED);
        lh_test_require(test, peer.calls == 5 && !stage_state->stages && !loaded_state->starts &&
                                  !image->prepared);
        return;
    }
    if (!strcmp(selector, "signed_incompatible"))
    {
        put32(data + CNOR_MODULE_SIGNED_HEADER_BYTES + CNOR_MODULE_IMAGE_ABI_OFFSET, 9);
        memcpy(expected, data, sizeof(data));
        lh_test_require(test, cnor_module_image_load_signed(image, runtime, data, sizeof(data),
                                                            backend, loaded_state, NULL,
                                                            &verifier) == CNOR_INVALID);
        lh_test_require(test, peer.calls == 1 && !stage_state->stages);
        return;
    }
    lh_test_require(test, cnor_module_runtime_start(runtime, base_entry, base) == CNOR_OK);
    if (!strcmp(selector, "signed_file"))
    {
        lh_u8_t media[256] = {0}, sector[16], scratch[SIGNED_BYTES];
        memcpy(media, data, sizeof(data));
        cnor_fs_ramdisk_t disk;
        cnor_fs_extent_t volume;
        cnor_fs_extent_entry_t extent = {"signed.cnm", 0, sizeof(data), sizeof(data), false};
        cnor_fs_vfs_t vfs;
        cnor_fs_vfs_mount_t mount = {0}, *mounts[1];
        cnor_fs_vfs_file_t file = {0};
        lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), 16, false));
        lh_test_require(
            test, cnor_fs_extent_init(&volume, &disk.block, &extent, 1, sector, sizeof(sector)));
        lh_test_require(test, cnor_fs_vfs_init(&vfs, mounts, 1) &&
                                  cnor_fs_vfs_mount(&vfs, &mount, "ram", &volume.fs));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/signed.cnm", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_sys_module_image_load_signed_file(image, runtime, &file, scratch,
                                                                     8, backend, loaded_state, NULL,
                                                                     &verifier) == CNOR_INVALID);
        lh_test_require(test, !peer.calls);
        lh_test_require(test, cnor_sys_module_image_load_signed_file(
                                  image, runtime, &file, scratch, sizeof(scratch), backend,
                                  loaded_state, NULL, &verifier) == CNOR_OK);
        lh_test_require(test, cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&mount));
        memset(scratch, 0, sizeof(scratch));
    }
    else
    {
        lh_test_require(test,
                        cnor_module_image_load_signed(image, runtime, data, sizeof(data), backend,
                                                      loaded_state, NULL, &verifier) == CNOR_OK);
    }
    memset(data, 0, sizeof(data));
    lh_test_require(test, peer.calls == 1 && stage_state->stages == 1 && image->prepared &&
                              loaded_state->starts == 1);
    lh_test_require(test, cnor_module_runtime_stop(base_entry) == CNOR_BUSY);
    lh_test_require(test, cnor_module_image_unload(image) == CNOR_OK && loaded_state->stops == 1);
    lh_test_require(test,
                    cnor_module_runtime_stop(base_entry) == CNOR_OK && !runtime->registry.count);
}

/**
 * @brief Run selected runtime and dynamic module test cases.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_memory_range_t memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    cnor_boot_info_t boot = {CNOR_BOOT_VERSION, &memory, 1, NULL};
    cnor_module_runtime_t runtime;
    const cnor_service_t *slots[3];
    lh_test_require(test, cnor_module_runtime_init(&runtime, slots, 3, &boot));
    state_t base_state = {0}, loaded_state = {0}, peer_state = {0};
    cnor_module_t base = {CNOR_MODULE_VERSION, 1, NULL, 0, start, stop, &base_state};
    cnor_module_runtime_entry_t base_entry = {0}, peer_entry = {0};
    cnor_module_image_t image = {0};
    backend_state_t stage_state = {0};
    cnor_module_image_backend_t backend = {40, 4, stage, release, &stage_state};
    lh_u8_t bytes[48];
    fixture(bytes);
    if (!strncmp(selected, "signed_", 7))
    {
        signed_test(test, selected, &runtime, &base, &base_entry, &image, &backend, &loaded_state);
        return;
    }
    if (!strncmp(selected, "bound_", 6))
    {
        bound_test(test, selected, &runtime, &base, &base_entry, &image, &backend, &loaded_state);
        return;
    }
    if (!strcmp(selected, "parse"))
    {
        cnor_module_image_view_t view;
        lh_test_require(test, cnor_module_image_parse(bytes, sizeof(bytes), 40, 4, &view));
        lh_test_require(test, view.id == 2 && view.payload_size == 8 && view.start == 0 &&
                                  view.stop == 4);
        lh_test_require(test, cnor_module_image_requirement(&view, 0) == 1 &&
                                  !cnor_module_image_requirement(&view, 1));
        for (lh_usize_t size = 0; size < sizeof(bytes); ++size)
        {
            lh_test_require(test, !cnor_module_image_parse(bytes, size, 40, 4, &view));
        }
        lh_test_require(test, !cnor_module_image_parse(bytes, sizeof(bytes), 3, 4, &view));
        lh_test_require(test, !cnor_module_image_parse(bytes, sizeof(bytes), 40, 3, &view));
        put32(bytes + 8, 2);
        lh_test_require(test, !cnor_module_image_parse(bytes, sizeof(bytes), 40, 4, &view));
        fixture(bytes);
        put32(bytes + 28, 2);
        lh_test_require(test, !cnor_module_image_parse(bytes, sizeof(bytes), 40, 4, &view));
        fixture(bytes);
        put32(bytes + 32, 8);
        lh_test_require(test, !cnor_module_image_parse(bytes, sizeof(bytes), 40, 4, &view));
        fixture(bytes);
        put32(bytes + 36, 2);
        lh_test_require(test, !cnor_module_image_parse(bytes, sizeof(bytes), 40, 4, &view));
        fixture(bytes);
        put32(bytes + 20, UINT32_MAX);
        lh_test_require(test, !cnor_module_image_parse(bytes, sizeof(bytes), 40, 4, &view));
        return;
    }
    if (!strcmp(selected, "missing"))
    {
        lh_test_require(test, cnor_module_image_load(&image, &runtime, bytes, sizeof(bytes),
                                                     &backend, &loaded_state) == CNOR_DEPENDENCY);
        lh_test_require(test, !image.prepared && stage_state.releases == 1 &&
                                  !loaded_state.starts && !runtime.registry.count);
        return;
    }
    lh_test_require(test, cnor_module_runtime_start(&runtime, &base_entry, &base) == CNOR_OK);
    if (!strcmp(selected, "duplicate"))
    {
        lh_test_require(test,
                        cnor_module_runtime_start(&runtime, &peer_entry, &base) == CNOR_DUPLICATE);
        lh_test_require(test, base_state.starts == 1 && !peer_entry.owner);
        lh_test_require(test, cnor_module_runtime_stop(&base_entry) == CNOR_OK);
        return;
    }
    if (!strcmp(selected, "stage_fail") || !strcmp(selected, "start_fail") ||
        !strcmp(selected, "bad_backend") || !strcmp(selected, "rollback_retry"))
    {
        stage_state.fail_stage = !strcmp(selected, "stage_fail");
        loaded_state.fail = !strcmp(selected, "start_fail") || !strcmp(selected, "rollback_retry");
        stage_state.bad_callback = !strcmp(selected, "bad_backend");
        stage_state.fail_release = !strcmp(selected, "rollback_retry");
        cnor_status_t expected = stage_state.fail_release ? CNOR_RELEASE_FAILED
                                 : loaded_state.fail      ? CNOR_START_FAILED
                                                          : CNOR_LOAD_FAILED;
        lh_test_require(test, cnor_module_image_load(&image, &runtime, bytes, sizeof(bytes),
                                                     &backend, &loaded_state) == expected);
        lh_test_require(test,
                        !loaded_state.starts && !loaded_state.stops && runtime.registry.count == 1);
        lh_test_require(test, image.prepared == stage_state.fail_release);
        if (image.prepared)
        {
            stage_state.fail_release = false;
            lh_test_require(test, cnor_module_image_unload(&image) == CNOR_OK);
        }
        lh_test_require(test, cnor_module_runtime_stop(&base_entry) == CNOR_OK);
        return;
    }
    if (!strcmp(selected, "file"))
    {
        lh_u8_t media[128] = {0}, sector[16], scratch[64];
        memcpy(media, bytes, sizeof(bytes));
        cnor_fs_ramdisk_t disk;
        cnor_fs_extent_t volume;
        cnor_fs_extent_entry_t extent = {"module.cnm", 0, sizeof(bytes), sizeof(bytes), false};
        cnor_fs_vfs_t vfs;
        cnor_fs_vfs_mount_t mount = {0}, *mounts[1];
        cnor_fs_vfs_file_t file = {0};
        lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), 16, false));
        lh_test_require(
            test, cnor_fs_extent_init(&volume, &disk.block, &extent, 1, sector, sizeof(sector)));
        lh_test_require(test, cnor_fs_vfs_init(&vfs, mounts, 1) &&
                                  cnor_fs_vfs_mount(&vfs, &mount, "ram", &volume.fs));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/module.cnm", CNOR_FS_READ, &file));
        lh_test_require(test,
                        cnor_sys_module_image_load_file(&image, &runtime, &file, scratch, 8,
                                                        &backend, &loaded_state) == CNOR_INVALID);
        lh_test_require(test, cnor_sys_module_image_load_file(&image, &runtime, &file, scratch,
                                                              sizeof(scratch), &backend,
                                                              &loaded_state) == CNOR_OK);
        lh_test_require(test, cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&mount));
        memset(scratch, 0, sizeof(scratch));
    }
    else
    {
        loaded_state.runtime = &runtime;
        if (!strcmp(selected, "no_stop"))
        {
            put32(bytes + 32, UINT32_MAX);
        }
        lh_test_require(test, cnor_module_image_load(&image, &runtime, bytes, sizeof(bytes),
                                                     &backend, &loaded_state) == CNOR_OK);
    }
    lh_test_require(test, image.prepared && loaded_state.starts == 1 &&
                              cnor_module_runtime_stop(&base_entry) == CNOR_BUSY);
    cnor_module_image_t copied = image;
    lh_test_require(test, cnor_module_image_unload(&copied) == CNOR_INVALID);
    cnor_module_runtime_entry_t copied_base = base_entry;
    lh_test_require(test, cnor_module_runtime_stop(&copied_base) == CNOR_INVALID);
    cnor_service_lease_t lease = {0};
    lh_test_require(test, cnor_module_runtime_acquire(&runtime, 2, &lease));
    lh_test_require(test, cnor_module_runtime_descriptor(&lease) == &image.module);
    lh_test_require(test, cnor_module_image_unload(&image) == CNOR_BUSY && !loaded_state.stops &&
                              !stage_state.releases);
    lh_test_require(test, cnor_module_runtime_release(&runtime, &lease));
    lh_u32_t dependency = 2;
    cnor_module_t peer = {CNOR_MODULE_VERSION, 3, &dependency, 1, start, stop, &peer_state};
    lh_test_require(test, cnor_module_runtime_start(&runtime, &peer_entry, &peer) == CNOR_OK);
    lh_test_require(test, cnor_module_image_unload(&image) == CNOR_BUSY);
    lh_test_require(test, cnor_module_runtime_stop(&peer_entry) == CNOR_OK);
    if (!strcmp(selected, "release_retry"))
    {
        stage_state.fail_release = true;
        lh_test_require(test, cnor_module_image_unload(&image) == CNOR_RELEASE_FAILED &&
                                  image.prepared && loaded_state.stops == 1);
        lh_test_require(test, !cnor_module_runtime_acquire(&runtime, 2, &lease));
        stage_state.fail_release = false;
    }
    lh_test_require(test, cnor_module_image_unload(&image) == CNOR_OK && !image.prepared);
    lh_test_require(test, loaded_state.stops == (strcmp(selected, "no_stop") ? 1u : 0u));
    lh_test_require(test,
                    cnor_module_runtime_stop(&base_entry) == CNOR_OK && !runtime.registry.count);
    lh_test_require(test, base_state.stops == 1);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("sys.module_runtime", "parse", run_case),
    lh_test_entry_initializer("sys.module_runtime", "missing", run_case),
    lh_test_entry_initializer("sys.module_runtime", "duplicate", run_case),
    lh_test_entry_initializer("sys.module_runtime", "stage_fail", run_case),
    lh_test_entry_initializer("sys.module_runtime", "start_fail", run_case),
    lh_test_entry_initializer("sys.module_runtime", "bad_backend", run_case),
    lh_test_entry_initializer("sys.module_runtime", "rollback_retry", run_case),
    lh_test_entry_initializer("sys.module_runtime", "file", run_case),
    lh_test_entry_initializer("sys.module_runtime", "lifecycle", run_case),
    lh_test_entry_initializer("sys.module_runtime", "release_retry", run_case),
    lh_test_entry_initializer("sys.module_runtime", "no_stop", run_case),
    lh_test_entry_initializer("sys.module_runtime", "bound_parse", run_case),
    lh_test_entry_initializer("sys.module_runtime", "bound_mismatch", run_case),
    lh_test_entry_initializer("sys.module_runtime", "bound_missing", run_case),
    lh_test_entry_initializer("sys.module_runtime", "bound_invalid", run_case),
    lh_test_entry_initializer("sys.module_runtime", "bound_rollback", run_case),
    lh_test_entry_initializer("sys.module_runtime", "bound_lifecycle", run_case),
    lh_test_entry_initializer("sys.module_runtime", "signed_malformed", run_case),
    lh_test_entry_initializer("sys.module_runtime", "signed_tamper", run_case),
    lh_test_entry_initializer("sys.module_runtime", "signed_incompatible", run_case),
    lh_test_entry_initializer("sys.module_runtime", "signed_lifecycle", run_case),
    lh_test_entry_initializer("sys.module_runtime", "signed_file", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
