/**
 * @file
 * @brief Actual native module independent of the source mount lifetime.
 */
#include "targets/qemu/module/probe.h"
#include "targets/qemu/module/fixture.h"
#include "targets/qemu/module/native.h"
#include "cnor/module/image/file.h"
#include "cnor/service.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
#    include "targets/qemu/module/sign/load.h"
#    include "cnor/device/catalog.h"

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */

/**
 * @brief Module file buffer capacity, independent of the executable arena.
 */
#ifndef CNOR_QEMU_MODULE_FILE_BYTES
#    define CNOR_QEMU_MODULE_FILE_BYTES 8192u

#endif /* CNOR_QEMU_MODULE_FILE_BYTES */
/**
 * @brief Caller-owned image buffer, never used for execution.
 */
static cnor_uint8_t file_bytes[CNOR_QEMU_MODULE_FILE_BYTES];
/**
 * @brief Stable loaded module storage.
 */
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
static cnor_device_catalog_binding_t catalog;
#else
static cnor_module_image_t image;

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */

/**
 * @brief Trusted context borrowed by the synchronous source visitor.
 */
struct cnor_qemu_module_request
{
    /**
     * @brief Live runtime namespace.
     */
    cnor_module_runtime_t *runtime;
    /**
     * @brief Trusted native image backend.
     */
    const cnor_module_image_backend_t *backend;
    /**
     * @brief Trusted module context.
     */
    cnor_qemu_module_fixture_t *fixture;
    /**
     * @brief Trusted exact binding declarations for the file.
     */
    const cnor_module_bindings_t *bindings;
    /**
     * @brief Canonical module path within the source namespace.
     */
    const char *path;
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
    /**
     * @brief Path of the independent provider.
     */
    const char *provider_path;
    /**
     * @brief Exclusive provider backend.
     */
    const cnor_module_image_backend_t *provider_backend;
    /**
     * @brief Trusted provider callback context.
     */
    cnor_qemu_module_provider_t *provider;

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */
    /**
     * @brief Exact ABI declaration of the prerequisite.
     */
    const cnor_module_bindings_t *base_bindings;
};
/**
 * @brief Alias for one module load request.
 */
typedef struct cnor_qemu_module_request cnor_qemu_module_request_t;

#if !defined(CNOR_QEMU_USE_SIGNED_MODULE)
/**
 * @brief Start the static prerequisite using the same lifecycle descriptor.
 * @param[in,out] context Caller-owned active flag.
 * @param[in] boot Valid boot contract.
 * @return CNOR_OK after activation.
 */
static cnor_status_t
base_start(void *context, const cnor_boot_info_t *boot)
{
    cnor_bool_t *active = context;
    if (!boot || *active)
    {
        return CNOR_START_FAILED;
    }
    *active = CNOR_TRUE;
    return CNOR_OK;
}

/**
 * @brief Stop the static prerequisite.
 * @param[in,out] context Caller-owned active flag.
 */
static void
base_stop(void *context)
{
    *(cnor_bool_t *)context = CNOR_FALSE;
}

/**
 * @brief Read the static provider's value through the imported native interface.
 * @param[in] context Active provider flag.
 * @return Expected sentinel only while the provider remains active.
 */
static cnor_uint32_t
base_read(const void *context)
{
    return *(const cnor_bool_t *)context ? CNOR_QEMU_MODULE_COOKIE : 0;
}

#endif /* !defined(CNOR_QEMU_USE_SIGNED_MODULE) */

/**
 * @brief Open and load the separately compiled module through the temporary mount.
 * @param[in,out] context Trusted load request.
 * @param[in,out] vfs Borrowed source namespace.
 * @return true after successful module activation and close.
 */
static cnor_bool_t
load_source(void *context, cnor_vfs_t *vfs)
{
    cnor_qemu_module_request_t *request = context;
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
    return cnor_qemu_module_signed_load(
        &catalog, request->runtime, vfs, request->path, file_bytes, sizeof(file_bytes),
        request->backend, request->fixture, request->bindings, request->provider_path,
        request->provider_backend, request->provider, request->base_bindings);
#else
    cnor_vfs_file_t file;
    file.mount = CNOR_NULL;
    if (!cnor_vfs_open(vfs, request->path, CNOR_FS_READ, &file))
    {
        return CNOR_FALSE;
    }
    cnor_bool_t ok = cnor_module_image_load_file_bound(
                         &image, request->runtime, &file, file_bytes, sizeof(file_bytes),
                         request->backend, request->fixture, request->bindings) == CNOR_OK;
    return cnor_vfs_close(&file) && ok;

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */
}

cnor_bool_t
cnor_qemu_module_probe(const cnor_boot_info_t *boot, cnor_virtual_t *space,
                       cnor_qemu_module_mount_fn_t mount, const char *path,
                       const char *provider_path)
{
    static cnor_qemu_module_pool_t pool;
    cnor_qemu_module_native_t native;
    cnor_module_image_backend_t backend;
    native.lease.pool = CNOR_NULL;
    cnor_module_code_policy_t minimum = space ? CNOR_MODULE_CODE_READ_ONLY : CNOR_MODULE_CODE_FLAT;
    if (!mount || !path || !cnor_qemu_module_pool_init(&pool, space) ||
        cnor_qemu_module_backend(&backend, &native, &pool, CNOR_MODULE_CODE_WX) ||
        !cnor_qemu_module_backend(&backend, &native, &pool, minimum))
    {
        return CNOR_FALSE;
    }

    cnor_module_runtime_t runtime;
    const cnor_service_t *slots[2];
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
    cnor_qemu_module_native_t provider_native;
    cnor_module_image_backend_t provider_backend;
    provider_native.lease.pool = CNOR_NULL;
    cnor_qemu_module_provider_t provider = {{CNOR_NULL, CNOR_NULL}, CNOR_FALSE, 0, 0};
    cnor_service_lease_t provider_lease = {0};
    if (!provider_path ||
        !cnor_qemu_module_backend(&provider_backend, &provider_native, &pool, minimum))
    {
        return CNOR_FALSE;
    }
    cnor_service_capability_t base_export = {CNOR_QEMU_MODULE_INPUT,
                                             CNOR_QEMU_MODULE_SERVICE_VERSION, &provider.input};
#else
    (void)provider_path;
    cnor_module_runtime_entry_t base_entry;
    base_entry.owner = CNOR_NULL;
    cnor_bool_t base_active = CNOR_FALSE;
    cnor_module_t base = {
        CNOR_MODULE_VERSION, CNOR_QEMU_MODULE_BASE_ID, CNOR_NULL, 0, base_start, base_stop,
        &base_active};
    cnor_qemu_module_input_t input = {&base_active, base_read};
    cnor_service_capability_t base_export = {CNOR_QEMU_MODULE_INPUT,
                                             CNOR_QEMU_MODULE_SERVICE_VERSION, &input};

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */
    cnor_qemu_module_fixture_t fixture = {CNOR_QEMU_MODULE_COOKIE,
                                          0,
                                          0,
                                          CNOR_NULL,
                                          {0},
                                          {CNOR_QEMU_MODULE_COMPATIBLE, CNOR_NULL, CNOR_NULL},
                                          0,
                                          0};
    cnor_module_bindings_t base_bindings = {CNOR_NULL, 0, CNOR_NULL, &base_export, 1};
    cnor_module_import_t required = {CNOR_QEMU_MODULE_BASE_ID, CNOR_QEMU_MODULE_INPUT,
                                     CNOR_QEMU_MODULE_SERVICE_VERSION};
    cnor_service_capability_t exports[] = {
        {CNOR_QEMU_MODULE_RESULT, CNOR_QEMU_MODULE_SERVICE_VERSION, &fixture.result},
        {CNOR_QEMU_MODULE_DRIVER, CNOR_QEMU_MODULE_SERVICE_VERSION, &fixture.driver}};
    cnor_module_bindings_t bindings = {&required, 1, &fixture.input, exports,
                                       sizeof(exports) / sizeof(exports[0])};
    cnor_service_lease_t lease;
    lease.registry = CNOR_NULL;
    lease.next = CNOR_NULL;
    lease.id = 0;
    lease.capability = CNOR_NULL;
    if (!cnor_module_runtime_init(&runtime, slots, 2, boot))
    {
        return CNOR_FALSE;
    }
#if !defined(CNOR_QEMU_USE_SIGNED_MODULE)
    if (cnor_module_runtime_start_bound(&runtime, &base_entry, &base, &base_bindings) != CNOR_OK)
    {
        return CNOR_FALSE;
    }

#endif /* !defined(CNOR_QEMU_USE_SIGNED_MODULE) */
    cnor_qemu_module_request_t request = {&runtime,      &backend,          &fixture,  &bindings,
                                          path,
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
                                          provider_path, &provider_backend, &provider,

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */
                                          &base_bindings};
    cnor_bool_t ok = mount(load_source, &request) && fixture.starts == 1u && !fixture.stops &&
                     fixture.cookie == CNOR_QEMU_MODULE_STARTED &&
                     fixture.result.value == CNOR_QEMU_MODULE_COOKIE &&
                     (!space || native.fault_seen);
    /* Destroy the original file buffer; the source mount has already been released. */
    for (cnor_size_t i = 0; i < sizeof(file_bytes); ++i)
    {
        file_bytes[i] = 0;
    }
    if (ok)
    {
        ok = cnor_module_runtime_acquire_service(
                 &runtime, CNOR_QEMU_MODULE_DYNAMIC_ID, CNOR_QEMU_MODULE_RESULT,
                 CNOR_QEMU_MODULE_SERVICE_VERSION, &lease) == CNOR_SERVICE_OK &&
             cnor_service_interface(&lease) == &fixture.result &&
             fixture.cookie == CNOR_QEMU_MODULE_STARTED;
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
        ok = ok && provider.active && provider.starts == 2u && provider.stops == 1u &&
             (!space || provider_native.fault_seen) &&
             cnor_module_arena_pool_used(&pool.pool) == 2u &&
             cnor_qemu_module_contains(&provider_native, (cnor_uintptr_t)provider.input.read) &&
             cnor_qemu_module_contains(&native, (cnor_uintptr_t)fixture.driver.probe) &&
             !cnor_qemu_module_contains(&native, (cnor_uintptr_t)provider.input.read) &&
             !cnor_qemu_module_contains(&provider_native, (cnor_uintptr_t)fixture.driver.probe) &&
             fixture.input == &provider.input &&
             cnor_module_runtime_acquire_service(
                 &runtime, CNOR_QEMU_MODULE_BASE_ID, CNOR_QEMU_MODULE_INPUT,
                 CNOR_QEMU_MODULE_SERVICE_VERSION, &provider_lease) == CNOR_SERVICE_OK &&
             cnor_service_interface(&provider_lease) == &provider.input &&
             provider.input.read(provider.input.context) == CNOR_QEMU_MODULE_COOKIE &&
             fixture.probes == 1u && !fixture.removes &&
             cnor_device_catalog_detach(&catalog) == CNOR_CATALOG_BUSY && fixture.removes == 1u &&
             !fixture.stops && provider.active && cnor_module_arena_pool_used(&pool.pool) == 2u;
#else
        ok = ok && base_active && cnor_module_arena_pool_used(&pool.pool) == 1u &&
             cnor_module_runtime_stop(&base_entry) == CNOR_BUSY &&
             cnor_module_image_unload(&image) == CNOR_BUSY;

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */
    }
    if (lease.registry)
    {
        ok = cnor_module_runtime_release(&runtime, &lease) && ok;
    }
    /* Prove stop reads its still-pinned import, not a stale result. */
    fixture.result.value = 0;
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
    if (provider_lease.registry)
    {
        /* Driver stops and its page is wiped, while the independent provider stays callable. */
        const cnor_uint8_t *driver_page =
            native.lease.pool ? pool.slots[native.lease.index].bytes : CNOR_NULL;
        cnor_bool_t busy = cnor_device_catalog_detach(&catalog) == CNOR_CATALOG_BUSY;
        cnor_bool_t cleared = driver_page != CNOR_NULL;
        for (cnor_size_t i = 0; cleared && i < CNOR_QEMU_MODULE_PAGE_BYTES; ++i)
        {
            cleared = driver_page[i] == 0;
        }
        ok = ok && busy && cleared && !native.lease.pool && provider.active &&
             fixture.stops == 1u && fixture.result.value == CNOR_QEMU_MODULE_COOKIE &&
             !fixture.input && provider.stops == 1u &&
             cnor_module_arena_pool_used(&pool.pool) == 1u &&
             cnor_qemu_module_contains(&provider_native, (cnor_uintptr_t)provider.input.read) &&
             provider.input.read(provider.input.context) == CNOR_QEMU_MODULE_COOKIE;
        ok = cnor_module_runtime_release(&runtime, &provider_lease) && ok;
    }
    cnor_bool_t stopped = cnor_device_catalog_detach(&catalog) == CNOR_CATALOG_OK &&
                          fixture.removes == 1u && !provider.active && !provider.input.read &&
                          provider.starts == 2u && provider.stops == 2u;
#else
    if (image.prepared)
    {
        ok = cnor_module_image_unload(&image) == CNOR_OK && ok;
    }
    cnor_bool_t stopped = cnor_module_runtime_stop(&base_entry) == CNOR_OK && !base_active;

#endif /* defined(CNOR_QEMU_USE_SIGNED_MODULE) */
    cnor_bool_t drained = cnor_qemu_module_finish(&pool);
    return ok && stopped && drained && !runtime.registry.count && !runtime.registry.leases &&
           fixture.starts == 1u && fixture.stops == 1u &&
           fixture.cookie == CNOR_QEMU_MODULE_STOPPED && !fixture.input &&
           fixture.result.value == CNOR_QEMU_MODULE_COOKIE;
}
