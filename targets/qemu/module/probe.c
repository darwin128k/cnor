/**
 * @file
 * @brief Actual native module independent of the source mount lifetime.
 */
#include "targets/qemu/module/probe.h"
#include "targets/qemu/module/fixture.h"
#include "cnor/module/image/file.h"
#include "cnor/service.h"
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
#    include "targets/qemu/module/sign/load.h"
#    include "cnor/device/catalog.h"
#endif

/**
 * @brief Module file buffer capacity, independent of the executable arena.
 */
#ifndef CNOR_QEMU_MODULE_FILE_BYTES
#    define CNOR_QEMU_MODULE_FILE_BYTES 8192u
#endif
/**
 * @brief Caller-owned image buffer, never used for execution.
 */
static uint8_t file_bytes[CNOR_QEMU_MODULE_FILE_BYTES];
/**
 * @brief Stable loaded module storage.
 */
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
static cnor_device_catalog_binding_t catalog;
#else
static cnor_module_image_t image;
#endif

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
    /**
     * @brief Trusted built-in prerequisite.
     */
    const cnor_module_t *base;
    /**
     * @brief Exact ABI declaration of the prerequisite.
     */
    const cnor_module_bindings_t *base_bindings;
};
/**
 * @brief Alias for one module load request.
 */
typedef struct cnor_qemu_module_request cnor_qemu_module_request_t;

/**
 * @brief Start the static prerequisite using the same lifecycle descriptor.
 * @param[in,out] context Caller-owned active flag.
 * @param[in] boot Valid boot contract.
 * @return CNOR_OK after activation.
 */
static cnor_status_t
base_start(void *context, const cnor_boot_info_t *boot)
{
    bool *active = context;
    if (!boot || *active)
    {
        return CNOR_START_FAILED;
    }
    *active = true;
    return CNOR_OK;
}

/**
 * @brief Stop the static prerequisite.
 * @param[in,out] context Caller-owned active flag.
 */
static void
base_stop(void *context)
{
    *(bool *)context = false;
}

/**
 * @brief Read the static provider's value through the imported native interface.
 * @param[in] context Active provider flag.
 * @return Expected sentinel only while the provider remains active.
 */
static uint32_t
base_read(const void *context)
{
    return *(const bool *)context ? CNOR_QEMU_MODULE_COOKIE : 0;
}

/**
 * @brief Open and load the separately compiled module through the temporary mount.
 * @param[in,out] context Trusted load request.
 * @param[in,out] vfs Borrowed source namespace.
 * @return true after successful module activation and close.
 */
static bool
load_source(void *context, cnor_vfs_t *vfs)
{
    cnor_qemu_module_request_t *request = context;
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
    return cnor_qemu_module_signed_load(&catalog, request->runtime, vfs, request->path, file_bytes,
                                        sizeof(file_bytes), request->backend, request->fixture,
                                        request->bindings, request->base, request->base_bindings);
#else
    cnor_vfs_file_t file;
    file.mount = NULL;
    if (!cnor_vfs_open(vfs, request->path, CNOR_FS_READ, &file))
    {
        return false;
    }
    bool ok = cnor_module_image_load_file_bound(&image, request->runtime, &file, file_bytes,
                                                sizeof(file_bytes), request->backend,
                                                request->fixture, request->bindings) == CNOR_OK;
    return cnor_vfs_close(&file) && ok;
#endif
}

bool
cnor_qemu_module_probe(const cnor_boot_info_t *boot, const cnor_module_image_backend_t *backend,
                       cnor_qemu_module_mount_fn_t mount, const char *path)
{
    cnor_module_runtime_t runtime;
    const cnor_service_t *slots[2];
#if !defined(CNOR_QEMU_USE_SIGNED_MODULE)
    cnor_module_runtime_entry_t base_entry;
    base_entry.owner = NULL;
#endif
    bool base_active = false;
    cnor_module_t base = {
        CNOR_MODULE_VERSION, CNOR_QEMU_MODULE_BASE_ID, NULL, 0, base_start, base_stop,
        &base_active};
    cnor_qemu_module_fixture_t fixture = {
        CNOR_QEMU_MODULE_COOKIE, 0, 0, NULL, {0}, {CNOR_QEMU_MODULE_COMPATIBLE, NULL, NULL}, 0, 0};
    cnor_qemu_module_input_t input = {&base_active, base_read};
    cnor_service_capability_t base_export = {CNOR_QEMU_MODULE_INPUT,
                                             CNOR_QEMU_MODULE_SERVICE_VERSION, &input};
    cnor_module_bindings_t base_bindings = {NULL, 0, NULL, &base_export, 1};
    cnor_module_import_t required = {CNOR_QEMU_MODULE_BASE_ID, CNOR_QEMU_MODULE_INPUT,
                                     CNOR_QEMU_MODULE_SERVICE_VERSION};
    cnor_service_capability_t exports[] = {
        {CNOR_QEMU_MODULE_RESULT, CNOR_QEMU_MODULE_SERVICE_VERSION, &fixture.result},
        {CNOR_QEMU_MODULE_DRIVER, CNOR_QEMU_MODULE_SERVICE_VERSION, &fixture.driver}};
    cnor_module_bindings_t bindings = {&required, 1, &fixture.input, exports,
                                       sizeof(exports) / sizeof(exports[0])};
    cnor_service_lease_t lease;
    lease.registry = NULL;
    lease.next = NULL;
    lease.id = 0;
    lease.capability = NULL;
    if (!mount || !path || !backend || !cnor_module_runtime_init(&runtime, slots, 2, boot))
    {
        return false;
    }
#if !defined(CNOR_QEMU_USE_SIGNED_MODULE)
    if (cnor_module_runtime_start_bound(&runtime, &base_entry, &base, &base_bindings) != CNOR_OK)
    {
        return false;
    }
#endif
    cnor_qemu_module_request_t request = {&runtime, backend, &fixture,      &bindings,
                                          path,     &base,   &base_bindings};
    bool ok = mount(load_source, &request) && fixture.starts == 1u && !fixture.stops &&
              fixture.cookie == CNOR_QEMU_MODULE_STARTED && base_active &&
              fixture.result.value == CNOR_QEMU_MODULE_COOKIE;
    /* Destroy the original file buffer; the source mount has already been released. */
    for (size_t i = 0; i < sizeof(file_bytes); ++i)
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
        ok = ok && fixture.probes == 1u && !fixture.removes &&
             cnor_device_catalog_detach(&catalog) == CNOR_CATALOG_BUSY && fixture.removes == 1u &&
             !fixture.stops && base_active;
#else
        ok = ok && cnor_module_runtime_stop(&base_entry) == CNOR_BUSY &&
             cnor_module_image_unload(&image) == CNOR_BUSY;
#endif
    }
    if (lease.registry)
    {
        ok = cnor_module_runtime_release(&runtime, &lease) && ok;
    }
    /* Prove stop reads its still-pinned import, not a stale result. */
    fixture.result.value = 0;
#if defined(CNOR_QEMU_USE_SIGNED_MODULE)
    bool stopped = cnor_device_catalog_detach(&catalog) == CNOR_CATALOG_OK && fixture.removes == 1u;
#else
    if (image.prepared)
    {
        ok = cnor_module_image_unload(&image) == CNOR_OK && ok;
    }
    bool stopped = cnor_module_runtime_stop(&base_entry) == CNOR_OK;
#endif
    return ok && stopped && !base_active && !runtime.registry.count && !runtime.registry.leases &&
           fixture.starts == 1u && fixture.stops == 1u &&
           fixture.cookie == CNOR_QEMU_MODULE_STOPPED && !fixture.input &&
           fixture.result.value == CNOR_QEMU_MODULE_COOKIE;
}
