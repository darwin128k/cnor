/**
 * @file
 * @brief Catalog selection, authenticated loading and failure ownership regressions.
 */
#include "cnor/device/catalog.h"
#include "cnor/sys/dev/catalog/file.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/extent.h"
#include "cnor/module/image/signed/format.h"
#include "cnor/service.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

/**
 * @brief Test envelope length with one export and eight code bytes.
 */
#ifndef IMAGE_BYTES
#    define IMAGE_BYTES (CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES + CNOR_MODULE_IMAGE_CAP_BYTES + 8u)
#endif /* IMAGE_BYTES */
/**
 * @brief Test signed envelope length.
 */
#ifndef ENVELOPE_BYTES
#    define ENVELOPE_BYTES (CNOR_MODULE_SIGNED_HEADER_BYTES + IMAGE_BYTES + 1u)
#endif /* ENVELOPE_BYTES */

/**
 * @brief Shared fixture with deterministic authentication and injected failures.
 */
struct fixture
{
    /**
     * @brief Complete fake signed envelope.
     */
    lh_u8_t bytes[ENVELOPE_BYTES];
    /**
     * @brief Count of source reads.
     */
    unsigned reads;
    /**
     * @brief Count of native stages.
     */
    unsigned stages;
    /**
     * @brief Count of native releases.
     */
    unsigned releases;
    /**
     * @brief Count of successful starts.
     */
    unsigned starts;
    /**
     * @brief Count of stops.
     */
    unsigned stops;
    /**
     * @brief Count of device probes.
     */
    unsigned probes;
    /**
     * @brief Count of remove attempts.
     */
    unsigned removes;
    /**
     * @brief Inject source failure.
     */
    lh_bool_t source_fail;
    /**
     * @brief Inject probe failure.
     */
    lh_bool_t probe_fail;
    /**
     * @brief Inject remove failure.
     */
    lh_bool_t remove_fail;
    /**
     * @brief Inject release failure.
     */
    lh_bool_t release_fail;
};
/**
 * @brief Alias for one test state.
 */
typedef struct fixture fixture_t;

/**
 * @brief Encode a test word.
 * @param[out] data Four writable bytes.
 * @param[in] value Test value.
 */
static void
put(lh_u8_t *data, lh_u32_t value)
{
    for (unsigned i = 0; i < 4; ++i)
    {
        data[i] = (lh_u8_t)(value >> (i * 8));
    }
}

/**
 * @brief Construct a valid test envelope with an exact driver export.
 * @param[in,out] f Fixture state.
 */
static void
make_image(fixture_t *f)
{
    lh_u8_t *data = f->bytes;
    put(data, CNOR_MODULE_SIGNED_MAGIC);
    put(data + CNOR_MODULE_SIGNED_VERSION_OFFSET, CNOR_MODULE_SIGNED_VERSION);
    put(data + CNOR_MODULE_SIGNED_ALGORITHM_OFFSET, 1);
    put(data + CNOR_MODULE_SIGNED_KEY_OFFSET, 7);
    put(data + CNOR_MODULE_SIGNED_IMAGE_OFFSET, IMAGE_BYTES);
    put(data + CNOR_MODULE_SIGNED_SIGNATURE_OFFSET, 1);
    data += CNOR_MODULE_SIGNED_HEADER_BYTES;
    put(data, CNOR_MODULE_IMAGE_MAGIC);
    put(data + CNOR_MODULE_IMAGE_FORMAT_OFFSET, CNOR_MODULE_IMAGE_BOUND_FORMAT);
    put(data + CNOR_MODULE_IMAGE_ABI_OFFSET, CNOR_MODULE_VERSION);
    put(data + CNOR_MODULE_IMAGE_MACHINE_OFFSET, 40);
    put(data + CNOR_MODULE_IMAGE_ID_OFFSET, 2);
    put(data + CNOR_MODULE_IMAGE_PAYLOAD_OFFSET, 8);
    put(data + CNOR_MODULE_IMAGE_STOP_OFFSET, 4);
    put(data + CNOR_MODULE_IMAGE_EXPORT_COUNT_OFFSET, 1);
    data += CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES;
    put(data, 2);
    put(data + CNOR_MODULE_IMAGE_CAP_VERSION_OFFSET, CNOR_DEVICE_DRIVER_VERSION);
    memcpy(data + CNOR_MODULE_IMAGE_CAP_NAME_OFFSET, CNOR_DEVICE_DRIVER_CONTRACT,
           sizeof(CNOR_DEVICE_DRIVER_CONTRACT));
    f->bytes[ENVELOPE_BYTES - 1] = 0x5a;
}

/**
 * @brief Return the exact trusted fixture from the selected locator.
 * @param[in,out] context Fixture state.
 * @param[in] locator Selected locator.
 * @param[out] bytes Destination.
 * @param[in] capacity Destination size.
 * @param[out] size Exact bytes copied.
 * @return true on success.
 */
static lh_bool_t
read_image(void *context, const char *locator, lh_u8_t *bytes, lh_usize_t capacity,
           lh_usize_t *size)
{
    fixture_t *f = context;
    ++f->reads;
    if (f->source_fail || strcmp(locator, "specific") || capacity < ENVELOPE_BYTES)
    {
        return false;
    }
    memcpy(bytes, f->bytes, ENVELOPE_BYTES);
    *size = ENVELOPE_BYTES;
    return true;
}

/**
 * @brief Fake verifier for control-flow tests, not cryptography.
 * @param[in,out] context Fixture state.
 * @param[in] algorithm Test algorithm.
 * @param[in] key Test key.
 * @param[in] message Complete message.
 * @param[in] message_size Message length.
 * @param[in] signature Fake signature.
 * @param[in] signature_size Fake signature length.
 * @return true for the expected test message and signature.
 */
static lh_bool_t
verify(void *context, lh_u32_t algorithm, lh_u32_t key, const lh_u8_t *message,
       lh_usize_t message_size, const lh_u8_t *signature, lh_usize_t signature_size)
{
    fixture_t *f = context;
    return algorithm == 1 && key == 7 && message_size == ENVELOPE_BYTES - 1 &&
           !memcmp(message, f->bytes, message_size) && signature_size == 1 && *signature == 0x5a;
}

/**
 * @brief Record module activation.
 * @param[in,out] context Fixture state.
 * @param[in] boot Boot info.
 * @return Activation result.
 */
static cnor_status_t
start(void *context, const cnor_boot_info_t *boot)
{
    if (!boot)
    {
        return CNOR_START_FAILED;
    }
    ++((fixture_t *)context)->starts;
    return CNOR_OK;
}

/**
 * @brief Record module shutdown.
 * @param[in,out] context Fixture state.
 */
static void
stop(void *context)
{
    ++((fixture_t *)context)->stops;
}

/**
 * @brief Simulate native staging.
 * @param[in,out] context Fixture state.
 * @param[in] view Validated image.
 * @param[out] start_fn Start callback.
 * @param[out] stop_fn Stop callback.
 * @return true on successful stage.
 */
static lh_bool_t
stage(void *context, const cnor_module_image_view_t *view, cnor_module_start_fn_t *start_fn,
      cnor_module_stop_fn_t *stop_fn)
{
    ++((fixture_t *)context)->stages;
    *start_fn = start;
    *stop_fn = stop;
    return view->payload_size == 8;
}

/**
 * @brief Simulate a retryable native release.
 * @param[in,out] context Fixture state.
 * @return true when released.
 */
static lh_bool_t
release(void *context)
{
    fixture_t *f = context;
    ++f->releases;
    return !f->release_fail;
}

/**
 * @brief Record a driver probe after activation.
 * @param[in,out] context Fixture state.
 * @param[in] device Selected device.
 * @return true when bound.
 */
static lh_bool_t
probe(void *context, const cnor_dev_t *device)
{
    fixture_t *f = context;
    ++f->probes;
    return !f->probe_fail && device->id == 1 && f->starts > f->stops;
}

/**
 * @brief Record retryable driver removal before module stop.
 * @param[in,out] context Fixture state.
 * @return true after removal.
 */
static lh_bool_t
remove_driver(void *context)
{
    fixture_t *f = context;
    ++f->removes;
    return !f->remove_fail && f->starts > f->stops;
}

/**
 * @brief Simulate a temporary provider close failure.
 */
static lh_bool_t fail_close;

/**
 * @brief Fail or delegate a provider close.
 * @param[in,out] context Live extent volume.
 * @param[in] file Provider file cookie.
 * @return true after successful close.
 */
static lh_bool_t
retry_close(void *context, lh_u32_t file)
{
    cnor_fs_extent_t *volume = context;
    return !fail_close && volume->fs.close(context, file);
}

/**
 * @brief Verify bounded file reads and pending source cleanup.
 * @param[in,out] test Running test.
 */
static void
file_test(lh_test_t *test)
{
    lh_u8_t media[128], block_scratch[16], scratch[32];
    memset(media, 0x5a, sizeof(media));
    cnor_fs_ramdisk_t disk;
    lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), 16, false));
    cnor_fs_extent_entry_t entry = {"driver.cnm", 0, 32, 32, false};
    cnor_fs_extent_t volume;
    lh_test_require(test, cnor_fs_extent_init(&volume, &disk.block, &entry, 1, block_scratch,
                                              sizeof(block_scratch)));
    cnor_fs_t provider = volume.fs;
    provider.close = retry_close;
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t *slots[1], mount = {0};
    lh_test_require(test, cnor_fs_vfs_init(&vfs, slots, 1));
    lh_test_require(test, cnor_fs_vfs_mount(&vfs, &mount, "ram", &provider));
    cnor_sys_dev_catalog_file_t source = {&vfs, {0}};
    lh_usize_t size = 99;
    lh_test_require(
        test, !cnor_sys_dev_catalog_file_read(&source, "/ram/driver.cnm", scratch, 31, &size));
    lh_test_require(test, size == 99 && !source.file.mount);
    fail_close = true;
    lh_test_require(test, !cnor_sys_dev_catalog_file_read(&source, "/ram/driver.cnm", scratch,
                                                          sizeof(scratch), &size));
    lh_test_require(test, size == 99 && source.file.mount && !cnor_fs_vfs_unmount(&mount));
    lh_test_require(test, !cnor_sys_dev_catalog_file_read(&source, "/ram/driver.cnm", scratch,
                                                          sizeof(scratch), &size));
    fail_close = false;
    lh_test_require(test, cnor_sys_dev_catalog_file_close(&source));
    lh_test_require(test, cnor_sys_dev_catalog_file_read(&source, "/ram/driver.cnm", scratch,
                                                         sizeof(scratch), &size));
    lh_test_require(test, size == sizeof(scratch) && !memcmp(scratch, media, size) &&
                              cnor_fs_vfs_unmount(&mount));
}

/**
 * @brief Exercise one catalog behavior.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *case_name = lh_test_entry_get_name(lh_test_get_entry(test));
    if (!strcmp(case_name, "file"))
    {
        file_test(test);
        return;
    }
    fixture_t f = {0};
    make_image(&f);
    const char *compatible[] = {"test,specific", "test,generic"};
    cnor_dev_t device = {1, compatible, 2, NULL, 0};
    cnor_device_catalog_entry_t entries[] = {
        {"test,generic", "generic", 3, 1, 7, NULL, NULL, NULL},
        {"test,specific", "specific", 2, 1, 7, NULL, NULL, NULL}};
    const cnor_device_catalog_entry_t *selected = NULL;
    lh_test_require(test,
                    cnor_device_catalog_select(&device, entries, 2, &selected) == CNOR_CATALOG_OK);
    lh_test_require(test, selected == &entries[1]);
    if (!strcmp(case_name, "selection"))
    {
        entries[0] = entries[1];
        lh_test_require(test, cnor_device_catalog_select(&device, entries, 2, &selected) ==
                                  CNOR_CATALOG_AMBIGUOUS);
        lh_test_require(test, cnor_device_catalog_select(&device, NULL, 0, &selected) ==
                                  CNOR_CATALOG_NO_MATCH);
        entries[0].key = 0;
        lh_test_require(test, cnor_device_catalog_select(&device, entries, 2, &selected) ==
                                  CNOR_CATALOG_INVALID);
        return;
    }
    cnor_memory_range_t memory = {4096, 65536, CNOR_MEMORY_AVAILABLE};
    cnor_boot_info_t boot = {CNOR_BOOT_VERSION, &memory, 1, NULL};
    cnor_module_runtime_t runtime;
    const cnor_service_t *slots[3];
    lh_test_require(test, cnor_module_runtime_init(&runtime, slots, 3, &boot));
    cnor_device_catalog_binding_t instance = {0};
    cnor_device_catalog_source_t source = {read_image, &f};
    cnor_module_verifier_t verifier = {verify, &f};
    cnor_module_image_backend_t backend = {40, 4, stage, release, &f};
    cnor_dev_driver_t driver = {compatible[0], probe, remove_driver};
    cnor_service_capability_t exported = {CNOR_DEVICE_DRIVER_CONTRACT, CNOR_DEVICE_DRIVER_VERSION,
                                          &driver};
    cnor_module_bindings_t bindings = {NULL, 0, NULL, &exported, 1};
    entries[1].backend = &backend;
    entries[1].module_context = &f;
    entries[1].bindings = &bindings;
    lh_u8_t scratch[ENVELOPE_BYTES];
    cnor_device_catalog_status_t expected = CNOR_CATALOG_OK;
    if (!strcmp(case_name, "signer"))
    {
        entries[1].key = 8;
        expected = CNOR_CATALOG_AUTH_FAILED;
    }
    else if (!strcmp(case_name, "identity"))
    {
        entries[1].module_id = 4;
        expected = CNOR_CATALOG_AUTH_FAILED;
    }
    else if (!strcmp(case_name, "signature"))
    {
        f.bytes[ENVELOPE_BYTES - 1] = 0;
        expected = CNOR_CATALOG_AUTH_FAILED;
    }
    else if (!strcmp(case_name, "no_stop"))
    {
        put(f.bytes + CNOR_MODULE_SIGNED_HEADER_BYTES + CNOR_MODULE_IMAGE_STOP_OFFSET,
            CNOR_MODULE_IMAGE_NO_STOP);
        expected = CNOR_CATALOG_AUTH_FAILED;
    }
    else if (!strcmp(case_name, "source"))
    {
        f.source_fail = true;
        expected = CNOR_CATALOG_SOURCE_FAILED;
    }
    else if (!strcmp(case_name, "missing_export"))
    {
        exported.contract = "test.other";
        lh_u8_t *record = f.bytes + CNOR_MODULE_SIGNED_HEADER_BYTES +
                          CNOR_MODULE_IMAGE_BOUND_HEADER_BYTES + CNOR_MODULE_IMAGE_CAP_NAME_OFFSET;
        memset(record, 0, CNOR_MODULE_IMAGE_CAP_NAME_BYTES);
        memcpy(record, "test.other", sizeof("test.other"));
        expected = CNOR_CATALOG_BIND_FAILED;
    }
    else if (!strcmp(case_name, "mismatch"))
    {
        driver.compatible = compatible[1];
        expected = CNOR_CATALOG_BIND_FAILED;
    }
    else if (!strcmp(case_name, "probe"))
    {
        f.probe_fail = true;
        expected = CNOR_CATALOG_BIND_FAILED;
    }
    lh_test_require(test, cnor_device_catalog_attach(&instance, &runtime, &device, entries, 2,
                                                     &source, scratch, sizeof(scratch), &verifier,
                                                     &f) == expected);
    if (expected != CNOR_CATALOG_OK)
    {
        lh_test_require(test, !instance.self && !instance.image.prepared &&
                                  !runtime.registry.count &&
                                  !cnor_service_ref_count(&runtime.registry, 0));
        lh_test_require(test, f.reads == 1);
        lh_test_require(test, f.starts == f.stops && f.stages == f.releases);
        if (expected != CNOR_CATALOG_BIND_FAILED || !strcmp(case_name, "missing_export"))
        {
            lh_test_require(test, !f.stages && !f.probes);
        }
        return;
    }
    lh_test_require(test, f.stages == 1 && f.starts == 1 && f.probes == 1 &&
                              instance.binding.driver == &driver);
    lh_test_require(test, cnor_module_image_unload(&instance.image) == CNOR_BUSY);
    cnor_device_catalog_binding_t other = {0};
    lh_test_require(test, cnor_device_catalog_attach(&other, &runtime, &device, entries, 2, &source,
                                                     scratch, sizeof(scratch), &verifier,
                                                     &f) == CNOR_CATALOG_BUSY);
    lh_test_require(test, !other.self && f.reads == 1 && f.stages == 1);
    cnor_device_catalog_binding_t copy = instance;
    lh_test_require(test, cnor_device_catalog_detach(&copy) == CNOR_CATALOG_INVALID);
    lh_test_require(test, cnor_device_catalog_attach(&instance, &runtime, &device, entries, 2,
                                                     &source, scratch, sizeof(scratch), &verifier,
                                                     &f) == CNOR_CATALOG_BUSY);
    if (!strcmp(case_name, "remove_retry"))
    {
        f.remove_fail = true;
        lh_test_require(test, cnor_device_catalog_detach(&instance) == CNOR_CATALOG_CLEANUP_FAILED);
        lh_test_require(test, instance.binding.driver &&
                                  lh_ref_set_ref_get_owner(&instance.lease.reference) && !f.stops);
        f.remove_fail = false;
    }
    if (!strcmp(case_name, "external_lease"))
    {
        cnor_service_lease_t external = {0};
        lh_test_require(test, cnor_module_runtime_acquire(&runtime, 2, &external));
        lh_test_require(test, cnor_device_catalog_detach(&instance) == CNOR_CATALOG_BUSY);
        lh_test_require(test, !instance.binding.driver && instance.image.prepared && !f.stops);
        lh_test_require(test, cnor_service_release(&external));
    }
    if (!strcmp(case_name, "release_retry"))
    {
        f.release_fail = true;
        lh_test_require(test, cnor_device_catalog_detach(&instance) == CNOR_CATALOG_CLEANUP_FAILED);
        lh_test_require(test, !instance.binding.driver && instance.image.prepared && f.stops == 1);
        f.release_fail = false;
    }
    lh_test_require(test, cnor_device_catalog_detach(&instance) == CNOR_CATALOG_OK);
    lh_test_require(test, !instance.self && !instance.image.prepared && !runtime.registry.count &&
                              !cnor_service_ref_count(&runtime.registry, 0));
    lh_test_require(test, f.starts == 1 && f.stops == 1);
    lh_test_require(test, cnor_device_catalog_detach(&instance) == CNOR_CATALOG_OK);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("sys.dev_catalog", "selection", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "signer", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "identity", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "signature", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "no_stop", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "source", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "missing_export", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "mismatch", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "probe", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "lifecycle", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "remove_retry", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "external_lease", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "release_retry", run_case),
    lh_test_entry_initializer("sys.dev_catalog", "file", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
