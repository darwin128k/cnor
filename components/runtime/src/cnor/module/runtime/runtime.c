/**
 * @file
 * @brief Runtime module lifecycle built on the independent service registry.
 */
#include "cnor/module/runtime.h"
#include "cnor/service.h"
#include "cnor/boot.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Normalize registry outcomes into ordinary module lifecycle statuses.
 * @param[in] status Service registry operation result.
 * @return Corresponding module lifecycle result.
 */
static cnor_status_t
normalize(cnor_service_status_t status)
{
    switch (status)
    {
    case CNOR_SERVICE_OK:
        return CNOR_OK;
    case CNOR_SERVICE_DUPLICATE:
        return CNOR_DUPLICATE;
    case CNOR_SERVICE_DEPENDENCY:
        return CNOR_DEPENDENCY;
    case CNOR_SERVICE_CAPACITY:
        return CNOR_CAPACITY;
    case CNOR_SERVICE_BUSY:
        return CNOR_BUSY;
    default:
        return CNOR_INVALID;
    }
}

lh_bool_t
cnor_module_runtime_init(cnor_module_runtime_t *runtime, const cnor_service_t **slots,
                         lh_usize_t capacity, const cnor_boot_info_t *boot)
{
    if (!runtime || !cnor_boot_validate(boot) ||
        !cnor_service_init(&runtime->registry, slots, capacity))
    {
        return lh_bool_false;
    }
    runtime->boot = boot;
    runtime->busy = lh_bool_false;
    return lh_bool_true;
}

lh_usize_t
cnor_module_runtime_available(const cnor_module_runtime_t *runtime)
{
    if (!runtime || !runtime->boot || runtime->busy ||
        runtime->registry.count > runtime->registry.capacity)
    {
        return 0;
    }
    return runtime->registry.capacity - runtime->registry.count;
}

lh_bool_t
cnor_module_runtime_bindings_valid(lh_u32_t id, const cnor_module_bindings_t *bindings)
{
    if (!id)
    {
        return lh_bool_false;
    }
    if (!bindings)
    {
        return lh_bool_true;
    }
    if (bindings->import_count > CNOR_MODULE_BINDING_MAX ||
        bindings->export_count > CNOR_MODULE_BINDING_MAX ||
        (bindings->import_count && (!bindings->imports || !bindings->interfaces)) ||
        (bindings->export_count && !bindings->exports))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < bindings->import_count; ++i)
    {
        const cnor_module_import_t *import = &bindings->imports[i];
        if (!import->provider || import->provider == id || !import->contract ||
            !*import->contract || !import->version || bindings->interfaces[i] ||
            lh_str_ptr_equals(import->contract, CNOR_MODULE_RUNTIME_CONTRACT, lh_bool_false))
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            const cnor_module_import_t *prior = &bindings->imports[j];
            if (prior->provider == import->provider && prior->version == import->version &&
                lh_str_ptr_equals(prior->contract, import->contract, lh_bool_false))
            {
                return lh_bool_false;
            }
        }
    }
    for (lh_usize_t i = 0; i < bindings->export_count; ++i)
    {
        const cnor_service_capability_t *exported = &bindings->exports[i];
        if (!exported->contract || !*exported->contract || !exported->version ||
            !exported->interface ||
            lh_str_ptr_equals(exported->contract, CNOR_MODULE_RUNTIME_CONTRACT, lh_bool_false))
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            if (bindings->exports[j].version == exported->version &&
                lh_str_ptr_equals(bindings->exports[j].contract, exported->contract, lh_bool_false))
            {
                return lh_bool_false;
            }
        }
    }
    return lh_bool_true;
}

/**
 * @brief Clear the borrowed interface slots and release all acquired imports.
 * @param[in,out] entry Runtime-owned instance, not exposed to consumers.
 */
static void
release_imports(cnor_module_runtime_entry_t *entry)
{
    while (entry->import_count)
    {
        --entry->import_count;
        entry->bindings->interfaces[entry->import_count] = lh_null;
        (void)cnor_service_release(&entry->imports[entry->import_count]);
    }
    entry->bindings = lh_null;
}

/**
 * @brief Pin the exact providers before any module code runs.
 * @param[in,out] runtime Serialized runtime.
 * @param[in,out] entry Stable entry with initialized plan and empty leases.
 * @return CNOR_OK or CNOR_DEPENDENCY after partial rollback.
 */
static cnor_status_t
acquire_imports(cnor_module_runtime_t *runtime, cnor_module_runtime_entry_t *entry)
{
    if (entry->bindings)
    {
        for (lh_usize_t i = 0; i < entry->bindings->import_count; ++i)
        {
            const cnor_module_import_t *import = &entry->bindings->imports[i];
            entry->imports[i] = (cnor_service_lease_t){0};
            if (cnor_service_acquire(&runtime->registry, import->provider, import->contract,
                                     import->version, &entry->imports[i]) != CNOR_SERVICE_OK)
            {
                release_imports(entry);
                return CNOR_DEPENDENCY;
            }
            ++entry->import_count;
            entry->bindings->interfaces[i] = cnor_service_interface(&entry->imports[i]);
        }
    }
    return CNOR_OK;
}

cnor_status_t
cnor_module_runtime_start(cnor_module_runtime_t *runtime, cnor_module_runtime_entry_t *entry,
                          const cnor_module_t *module)
{
    return cnor_module_runtime_start_bound(runtime, entry, module, lh_null);
}

cnor_status_t
cnor_module_runtime_start_bound(cnor_module_runtime_t *runtime, cnor_module_runtime_entry_t *entry,
                                const cnor_module_t *module, const cnor_module_bindings_t *bindings)
{
    if (!runtime || !entry || !module || entry->owner || !runtime->boot ||
        module->version != CNOR_MODULE_VERSION || !module->id || !module->start ||
        (module->requires_count && !module->requires) ||
        !cnor_module_runtime_bindings_valid(module->id, bindings))
    {
        return CNOR_INVALID;
    }
    if (runtime->busy)
    {
        return CNOR_BUSY;
    }
    entry->bindings = bindings;
    entry->import_count = 0;
    entry->capabilities[0].contract = CNOR_MODULE_RUNTIME_CONTRACT;
    entry->capabilities[0].version = CNOR_MODULE_VERSION;
    entry->capabilities[0].interface = module;
    entry->service.capability_count = 1u;
    if (bindings)
    {
        for (lh_usize_t i = 0; i < bindings->export_count; ++i)
        {
            entry->capabilities[entry->service.capability_count++] = bindings->exports[i];
        }
    }
    entry->service.id = module->id;
    entry->service.parent = 0;
    entry->service.
        requires
    = module->
          requires;
    entry->service.requires_count = module->requires_count;
    entry->service.capabilities = entry->capabilities;
    /* Publication is invisible to runtime callers until activation finishes. */
    runtime->busy = lh_bool_true;
    cnor_status_t status = acquire_imports(runtime, entry);
    if (status == CNOR_OK)
    {
        status = normalize(cnor_service_publish(&runtime->registry, &entry->service));
        if (status == CNOR_OK)
        {
            if (module->start(module->context, runtime->boot) != CNOR_OK)
            {
                (void)cnor_service_withdraw(&runtime->registry, module->id);
                status = CNOR_START_FAILED;
            }
            else
            {
                entry->owner = runtime;
                entry->module = module;
            }
        }
    }
    if (status != CNOR_OK)
    {
        release_imports(entry);
    }
    runtime->busy = lh_bool_false;
    return status;
}

cnor_service_status_t
cnor_module_runtime_acquire_service(cnor_module_runtime_t *runtime, lh_u32_t id,
                                    const char *contract, lh_u32_t version,
                                    cnor_service_lease_t *lease)
{
    if (!runtime || !contract)
    {
        return CNOR_SERVICE_INVALID;
    }
    if (runtime->busy)
    {
        return CNOR_SERVICE_BUSY;
    }
    if (lh_str_ptr_equals(contract, CNOR_MODULE_RUNTIME_CONTRACT, lh_bool_false))
    {
        return CNOR_SERVICE_INVALID;
    }
    return cnor_service_acquire(&runtime->registry, id, contract, version, lease);
}

cnor_status_t
cnor_module_runtime_stop(cnor_module_runtime_entry_t *entry)
{
    if (!entry || !entry->owner || !entry->module)
    {
        return CNOR_INVALID;
    }
    cnor_module_runtime_t *runtime = entry->owner;
    if (runtime->busy)
    {
        return CNOR_BUSY;
    }
    lh_bool_t exact = lh_bool_false;
    for (lh_usize_t i = 0; i < runtime->registry.count; ++i)
    {
        if (runtime->registry.slots[i] == &entry->service)
        {
            exact = lh_bool_true;
            break;
        }
    }
    if (!exact)
    {
        return CNOR_INVALID;
    }
    runtime->busy = lh_bool_true;
    cnor_status_t status = normalize(cnor_service_withdraw(&runtime->registry, entry->module->id));
    if (status == CNOR_OK)
    {
        if (entry->module->stop)
        {
            entry->module->stop(entry->module->context);
        }
        release_imports(entry);
        entry->owner = lh_null;
        entry->module = lh_null;
    }
    runtime->busy = lh_bool_false;
    return status;
}

lh_bool_t
cnor_module_runtime_acquire(cnor_module_runtime_t *runtime, lh_u32_t id,
                            cnor_service_lease_t *lease)
{
    return runtime && !runtime->busy &&
           cnor_service_acquire(&runtime->registry, id, CNOR_MODULE_RUNTIME_CONTRACT,
                                CNOR_MODULE_VERSION, lease) == CNOR_SERVICE_OK;
}

const cnor_module_t *
cnor_module_runtime_descriptor(const cnor_service_lease_t *lease)
{
    const void *interface = cnor_service_interface(lease);
    if (!interface || lease->capability->version != CNOR_MODULE_VERSION ||
        !lh_str_ptr_equals(lease->capability->contract, CNOR_MODULE_RUNTIME_CONTRACT,
                           lh_bool_false))
    {
        return lh_null;
    }
    return interface;
}

lh_bool_t
cnor_module_runtime_release(cnor_module_runtime_t *runtime, cnor_service_lease_t *lease)
{
    return runtime && !runtime->busy && lease &&
           (!lh_ref_set_ref_get_owner(&lease->reference) ||
            lh_ref_set_ref_get_owner(&lease->reference) == &runtime->registry.references) &&
           cnor_service_release(lease);
}
