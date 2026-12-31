/**
 * @file
 * @brief Deterministic driver selection and explicit retryable ownership.
 */
#include "cnor/device/binding.h"
#include "cnor/device.h"
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

cnor_binding_status_t
cnor_device_bind(cnor_device_binding_t *binding, const cnor_device_t *device,
                 const cnor_driver_t *const *drivers, lh_size_t count, void *context)
{
    if (!binding)
    {
        return CNOR_BINDING_INVALID;
    }
    if (binding->busy || binding->driver)
    {
        return CNOR_BINDING_BUSY;
    }
    if (!cnor_device_validate(device) || (count && !drivers) ||
        count > LH_SIZE_MAX / sizeof(*drivers))
    {
        return CNOR_BINDING_INVALID;
    }
    lh_size_t best = LH_SIZE_MAX;
    const cnor_driver_t *selected = LH_NULL;
    lh_bool_t ambiguous = LH_FALSE;
    for (lh_size_t i = 0; i < count; ++i)
    {
        const cnor_driver_t *driver = drivers[i];
        if (!driver || !driver->compatible || !driver->compatible[0] || !driver->probe ||
            !driver->remove)
        {
            return CNOR_BINDING_INVALID;
        }
        lh_size_t rank = cnor_device_compatible_rank(device, driver->compatible);
        if (rank == LH_SIZE_MAX)
        {
            continue;
        }
        if (rank < best)
        {
            best = rank;
            selected = driver;
            ambiguous = LH_FALSE;
        }
        else if (rank == best)
        {
            ambiguous = LH_TRUE;
        }
    }
    if (!selected)
    {
        return CNOR_BINDING_NO_MATCH;
    }
    if (ambiguous)
    {
        return CNOR_BINDING_AMBIGUOUS;
    }
    binding->busy = LH_TRUE;
    lh_bool_t ok = selected->probe(context, device);
    binding->busy = LH_FALSE;
    if (!ok)
    {
        return CNOR_BINDING_PROBE_FAILED;
    }
    binding->device = device;
    binding->driver = selected;
    binding->context = context;
    return CNOR_BINDING_OK;
}

cnor_binding_status_t
cnor_device_unbind(cnor_device_binding_t *binding)
{
    if (!binding)
    {
        return CNOR_BINDING_INVALID;
    }
    if (binding->busy)
    {
        return CNOR_BINDING_BUSY;
    }
    if (!binding->driver)
    {
        return CNOR_BINDING_OK;
    }
    binding->busy = LH_TRUE;
    lh_bool_t ok = binding->driver->remove(binding->context);
    binding->busy = LH_FALSE;
    if (!ok)
    {
        return CNOR_BINDING_REMOVE_FAILED;
    }
    binding->device = LH_NULL;
    binding->driver = LH_NULL;
    binding->context = LH_NULL;
    return CNOR_BINDING_OK;
}
