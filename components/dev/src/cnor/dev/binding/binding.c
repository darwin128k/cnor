/**
 * @file
 * @brief Deterministic driver selection and explicit retryable ownership.
 */
#include "cnor/dev/binding.h"
#include "cnor/dev.h"
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include "lh/bool.h"
#include "lh/null.h"

cnor_dev_binding_status_t
cnor_dev_bind(cnor_dev_binding_t *binding, const cnor_dev_t *device,
              const cnor_dev_driver_t *const *drivers, lh_size_t count, void *context)
{
    if (!binding)
    {
        return CNOR_DEV_BINDING_INVALID;
    }
    if (binding->busy || binding->driver)
    {
        return CNOR_DEV_BINDING_BUSY;
    }
    if (!cnor_dev_validate(device) || (count && !drivers) || count > LH_SIZE_MAX / sizeof(*drivers))
    {
        return CNOR_DEV_BINDING_INVALID;
    }
    lh_size_t best = LH_SIZE_MAX;
    const cnor_dev_driver_t *selected = LH_NULL;
    lh_bool_t ambiguous = LH_FALSE;
    for (lh_size_t i = 0; i < count; ++i)
    {
        const cnor_dev_driver_t *driver = drivers[i];
        if (!driver || !driver->compatible || !driver->compatible[0] || !driver->probe ||
            !driver->remove)
        {
            return CNOR_DEV_BINDING_INVALID;
        }
        lh_size_t rank = cnor_dev_compatible_rank(device, driver->compatible);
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
        return CNOR_DEV_BINDING_NO_MATCH;
    }
    if (ambiguous)
    {
        return CNOR_DEV_BINDING_AMBIGUOUS;
    }
    binding->busy = LH_TRUE;
    lh_bool_t ok = selected->probe(context, device);
    binding->busy = LH_FALSE;
    if (!ok)
    {
        return CNOR_DEV_BINDING_PROBE_FAILED;
    }
    binding->device = device;
    binding->driver = selected;
    binding->context = context;
    return CNOR_DEV_BINDING_OK;
}

cnor_dev_binding_status_t
cnor_dev_unbind(cnor_dev_binding_t *binding)
{
    if (!binding)
    {
        return CNOR_DEV_BINDING_INVALID;
    }
    if (binding->busy)
    {
        return CNOR_DEV_BINDING_BUSY;
    }
    if (!binding->driver)
    {
        return CNOR_DEV_BINDING_OK;
    }
    binding->busy = LH_TRUE;
    lh_bool_t ok = binding->driver->remove(binding->context);
    binding->busy = LH_FALSE;
    if (!ok)
    {
        return CNOR_DEV_BINDING_REMOVE_FAILED;
    }
    binding->device = LH_NULL;
    binding->driver = LH_NULL;
    binding->context = LH_NULL;
    return CNOR_DEV_BINDING_OK;
}
