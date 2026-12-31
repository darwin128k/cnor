/**
 * @file
 * @brief Deterministic driver selection and explicit retryable ownership.
 */
#include "cnor/dev/binding.h"
#include "cnor/dev.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

cnor_dev_binding_status_t
cnor_dev_bind(cnor_dev_binding_t *binding, const cnor_dev_t *device,
              const cnor_dev_driver_t *const *drivers, lh_usize_t count, void *context)
{
    if (!binding)
    {
        return CNOR_DEV_BINDING_INVALID;
    }
    if (binding->busy || binding->driver)
    {
        return CNOR_DEV_BINDING_BUSY;
    }
    if (!cnor_dev_validate(device) || (count && !drivers) ||
        count > LH_USIZE_T_MAX / sizeof(*drivers))
    {
        return CNOR_DEV_BINDING_INVALID;
    }
    lh_usize_t best = LH_USIZE_T_MAX;
    const cnor_dev_driver_t *selected = lh_null;
    lh_bool_t ambiguous = lh_bool_false;
    for (lh_usize_t i = 0; i < count; ++i)
    {
        const cnor_dev_driver_t *driver = drivers[i];
        if (!driver || !driver->compatible || !driver->compatible[0] || !driver->probe ||
            !driver->remove)
        {
            return CNOR_DEV_BINDING_INVALID;
        }
        lh_usize_t rank = cnor_dev_compatible_rank(device, driver->compatible);
        if (rank == LH_USIZE_T_MAX)
        {
            continue;
        }
        if (rank < best)
        {
            best = rank;
            selected = driver;
            ambiguous = lh_bool_false;
        }
        else if (rank == best)
        {
            ambiguous = lh_bool_true;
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
    binding->busy = lh_bool_true;
    lh_bool_t ok = selected->probe(context, device);
    binding->busy = lh_bool_false;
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
    binding->busy = lh_bool_true;
    lh_bool_t ok = binding->driver->remove(binding->context);
    binding->busy = lh_bool_false;
    if (!ok)
    {
        return CNOR_DEV_BINDING_REMOVE_FAILED;
    }
    binding->device = lh_null;
    binding->driver = lh_null;
    binding->context = lh_null;
    return CNOR_DEV_BINDING_OK;
}
