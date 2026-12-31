/**
 * @file
 * @brief Independently compiled native service provider, never linked to the kernel.
 */
#include "targets/qemu/module/provider/fixture.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Native service implementation, callable only while leased.
 * @param[in] context Live provider state.
 * @return Sentinel only while the actual provider is active.
 */
lh_u32_t
cnor_qemu_native_provider_read(const void *context)
{
    const cnor_qemu_module_provider_t *provider = context;
    return provider && provider->active ? CNOR_QEMU_MODULE_COOKIE : 0;
}

/**
 * @brief Resolve the native service callback relative to copied code.
 * @param[out] read Writable service function pointer.
 */
void
cnor_qemu_native_provider_callback(cnor_qemu_module_value_fn_t *read)
    __attribute__((visibility("hidden")));

cnor_status_t
cnor_native_module_start(void *context, const cnor_boot_info_t *boot)
{
    cnor_qemu_module_provider_t *provider = context;
    if (!provider || provider->active || provider->input.read || !boot ||
        boot->version != CNOR_BOOT_VERSION || !boot->memory_count)
    {
        return CNOR_START_FAILED;
    }
    provider->input.context = provider;
    cnor_qemu_native_provider_callback(&provider->input.read);
    provider->active = lh_bool_true;
    ++provider->starts;
    return CNOR_OK;
}

void
cnor_native_module_stop(void *context)
{
    cnor_qemu_module_provider_t *provider = context;
    provider->active = lh_bool_false;
    provider->input.read = lh_null;
    provider->input.context = lh_null;
    ++provider->stops;
}
