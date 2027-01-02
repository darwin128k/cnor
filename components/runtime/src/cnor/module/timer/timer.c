/**
 * @file timer.c
 * @brief Compose periodic timer registration with an explicit module lifetime lease.
 */
#include "cnor/module/timer.h"
#include "cnor/timer.h"
#include "lh/core/null.h"

/**
 * @brief Resident trampoline guards the dynamic extent of a module listener.
 * @param[in,out] context Stable pinned timer binding.
 */
static void
deliver(void *context)
{
    cnor_module_timer_t *binding = context;
    const lh_bool_t was_busy = binding->busy;
    binding->busy = lh_bool_true;
    binding->listener(binding->context);
    binding->busy = was_busy;
}

cnor_status_t
cnor_module_timer_start(cnor_module_timer_t *binding, cnor_module_runtime_t *runtime,
                        lh_u32_t module, cnor_timer_t *timer, lh_u32_t frequency_hz,
                        cnor_timer_listener_fn_t listener, void *context)
{
    if (!binding || !runtime || !module || !timer || !timer->backend || !timer->backend->program ||
        !timer->backend->stop || !frequency_hz || !listener ||
        (binding->self && binding->self != binding))
    {
        return CNOR_INVALID;
    }
    if (binding->self || lh_ref_set_ref_get_owner(&binding->lease.reference) || timer->active)
    {
        return CNOR_BUSY;
    }
    if (!cnor_module_runtime_acquire(runtime, module, &binding->lease))
    {
        return CNOR_DEPENDENCY;
    }
    binding->self = binding;
    binding->runtime = runtime;
    binding->timer = timer;
    binding->listener = listener;
    binding->context = context;
    binding->registered = lh_bool_false;
    binding->busy = lh_bool_true;
    const lh_bool_t started = cnor_timer_start(timer, frequency_hz, deliver, binding);
    binding->busy = lh_bool_false;
    if (!started)
    {
        return cnor_module_timer_stop(binding) == CNOR_OK ? CNOR_START_FAILED : CNOR_RELEASE_FAILED;
    }
    binding->registered = lh_bool_true;
    return CNOR_OK;
}

cnor_status_t
cnor_module_timer_stop(cnor_module_timer_t *binding)
{
    if (!binding || (binding->self && binding->self != binding))
    {
        return CNOR_INVALID;
    }
    if (!binding->self)
    {
        return lh_ref_set_ref_get_owner(&binding->lease.reference) ? CNOR_INVALID : CNOR_OK;
    }
    if (binding->busy)
    {
        return CNOR_BUSY;
    }
    if (binding->registered)
    {
        binding->busy = lh_bool_true;
        const lh_bool_t stopped = cnor_timer_stop_exact(binding->timer, deliver, binding);
        binding->busy = lh_bool_false;
        if (!stopped)
        {
            return CNOR_INVALID;
        }
        binding->registered = lh_bool_false;
    }
    if (!cnor_module_runtime_release(binding->runtime, &binding->lease))
    {
        return CNOR_RELEASE_FAILED;
    }
    binding->self = lh_null;
    binding->runtime = lh_null;
    binding->timer = lh_null;
    binding->listener = lh_null;
    binding->context = lh_null;
    binding->registered = lh_bool_false;
    binding->busy = lh_bool_false;
    return CNOR_OK;
}
