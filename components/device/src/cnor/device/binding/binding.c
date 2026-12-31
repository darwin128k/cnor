/**
 * @file
 * @brief Deterministic driver selection and explicit retryable ownership.
 */
#include "cnor/device/binding.h"
#include "cnor/device.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_binding_status_t
cnor_device_bind(cnor_device_binding_t *binding, const cnor_device_t *device,
                 const cnor_driver_t *const *drivers, cnor_size_t count, void *context)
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
        count > CNOR_SIZE_MAX / sizeof(*drivers))
    {
        return CNOR_BINDING_INVALID;
    }
    cnor_size_t best = CNOR_SIZE_MAX;
    const cnor_driver_t *selected = CNOR_NULL;
    cnor_bool_t ambiguous = CNOR_FALSE;
    for (cnor_size_t i = 0; i < count; ++i)
    {
        const cnor_driver_t *driver = drivers[i];
        if (!driver || !driver->compatible || !driver->compatible[0] || !driver->probe ||
            !driver->remove)
        {
            return CNOR_BINDING_INVALID;
        }
        cnor_size_t rank = cnor_device_compatible_rank(device, driver->compatible);
        if (rank == CNOR_SIZE_MAX)
        {
            continue;
        }
        if (rank < best)
        {
            best = rank;
            selected = driver;
            ambiguous = CNOR_FALSE;
        }
        else if (rank == best)
        {
            ambiguous = CNOR_TRUE;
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
    binding->busy = CNOR_TRUE;
    cnor_bool_t ok = selected->probe(context, device);
    binding->busy = CNOR_FALSE;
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
    binding->busy = CNOR_TRUE;
    cnor_bool_t ok = binding->driver->remove(binding->context);
    binding->busy = CNOR_FALSE;
    if (!ok)
    {
        return CNOR_BINDING_REMOVE_FAILED;
    }
    binding->device = CNOR_NULL;
    binding->driver = CNOR_NULL;
    binding->context = CNOR_NULL;
    return CNOR_BINDING_OK;
}
