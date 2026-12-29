/**
 * @file
 * @brief Runtime module lifecycle built on the independent service registry.
 */
#include "cnor/module/runtime.h"
#include "cnor/service.h"
#include "cnor/boot.h"
#include "cnor/text.h"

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

bool
cnor_module_runtime_init(cnor_module_runtime_t *runtime, const cnor_service_t **slots,
                         size_t capacity, const cnor_boot_info_t *boot)
{
    if (!runtime || !cnor_boot_validate(boot) ||
        !cnor_service_init(&runtime->registry, slots, capacity))
    {
        return false;
    }
    runtime->boot = boot;
    runtime->busy = false;
    return true;
}

cnor_status_t
cnor_module_runtime_start(cnor_module_runtime_t *runtime, cnor_module_runtime_entry_t *entry,
                          const cnor_module_t *module)
{
    if (!runtime || !entry || !module || entry->owner || !runtime->boot ||
        module->version != CNOR_MODULE_VERSION || !module->id || !module->start ||
        (module->requires_count && !module->requires))
    {
        return CNOR_INVALID;
    }
    if (runtime->busy)
    {
        return CNOR_BUSY;
    }
    entry->capability.contract = CNOR_MODULE_RUNTIME_CONTRACT;
    entry->capability.version = CNOR_MODULE_VERSION;
    entry->capability.interface = module;
    entry->service.id = module->id;
    entry->service.parent = 0;
    entry->service.
        requires
    = module->
          requires;
    entry->service.requires_count = module->requires_count;
    entry->service.capabilities = &entry->capability;
    entry->service.capability_count = 1u;
    /* Publication is invisible to runtime callers until activation finishes. */
    runtime->busy = true;
    cnor_status_t status = normalize(cnor_service_publish(&runtime->registry, &entry->service));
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
    runtime->busy = false;
    return status;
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
    bool exact = false;
    for (size_t i = 0; i < runtime->registry.count; ++i)
    {
        if (runtime->registry.slots[i] == &entry->service)
        {
            exact = true;
            break;
        }
    }
    if (!exact)
    {
        return CNOR_INVALID;
    }
    runtime->busy = true;
    cnor_status_t status = normalize(cnor_service_withdraw(&runtime->registry, entry->module->id));
    if (status == CNOR_OK)
    {
        if (entry->module->stop)
        {
            entry->module->stop(entry->module->context);
        }
        entry->owner = NULL;
        entry->module = NULL;
    }
    runtime->busy = false;
    return status;
}

bool
cnor_module_runtime_acquire(cnor_module_runtime_t *runtime, uint32_t id,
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
    return interface && lease->capability->version == CNOR_MODULE_VERSION &&
                   cnor_text_equal(lease->capability->contract, CNOR_MODULE_RUNTIME_CONTRACT)
               ? interface : NULL;
}

bool
cnor_module_runtime_release(cnor_module_runtime_t *runtime, cnor_service_lease_t *lease)
{
    return runtime && !runtime->busy && lease &&
           (!lease->registry || lease->registry == &runtime->registry) &&
           cnor_service_release(lease);
}
