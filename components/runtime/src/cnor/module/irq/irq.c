/**
 * @file irq.c
 * @brief Compose interrupt registration with an explicit module lifetime lease.
 */
#include "cnor/module/irq.h"
#include "cnor/irq.h"
#include "lh/core/null.h"

/**
 * @brief Resident trampoline that guards the borrowed callback's dynamic extent.
 * @param[in,out] context Stable pinned IRQ binding.
 * @param[in] source Delivered controller-local source.
 */
static void
dispatch(void *context, lh_u32_t source)
{
    cnor_module_irq_t *binding = context;
    const lh_bool_t was_running = binding->running;
    binding->running = lh_bool_true;
    binding->handler(binding->context, source);
    binding->running = was_running;
}

cnor_status_t
cnor_module_irq_bind(cnor_module_irq_t *binding, cnor_module_runtime_t *runtime, lh_u32_t module,
                     cnor_irq_dispatcher_t *dispatcher, lh_u32_t source,
                     cnor_irq_handler_fn_t handler, void *context)
{
    if (!binding || !runtime || !module || !dispatcher || !handler ||
        (binding->self && binding->self != binding))
    {
        return CNOR_INVALID;
    }
    if (binding->self || lh_ref_set_ref_get_owner(&binding->lease.reference))
    {
        return CNOR_BUSY;
    }
    if (!cnor_module_runtime_acquire(runtime, module, &binding->lease))
    {
        return CNOR_DEPENDENCY;
    }
    binding->self = binding;
    binding->runtime = runtime;
    binding->dispatcher = dispatcher;
    binding->source = source;
    binding->handler = handler;
    binding->context = context;
    binding->registered = lh_bool_false;
    binding->running = lh_bool_false;
    if (!cnor_irq_bind(dispatcher, source, dispatch, binding))
    {
        return cnor_module_irq_unbind(binding) == CNOR_OK ? CNOR_BUSY : CNOR_RELEASE_FAILED;
    }
    binding->registered = lh_bool_true;
    return CNOR_OK;
}

cnor_status_t
cnor_module_irq_unbind(cnor_module_irq_t *binding)
{
    if (!binding || (binding->self && binding->self != binding))
    {
        return CNOR_INVALID;
    }
    if (!binding->self)
    {
        return lh_ref_set_ref_get_owner(&binding->lease.reference) ? CNOR_INVALID : CNOR_OK;
    }
    if (binding->running)
    {
        return CNOR_BUSY;
    }
    if (binding->registered)
    {
        if (!cnor_irq_unbind_exact(binding->dispatcher, binding->source, dispatch, binding))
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
    binding->dispatcher = lh_null;
    binding->source = 0;
    binding->handler = lh_null;
    binding->context = lh_null;
    binding->registered = lh_bool_false;
    binding->running = lh_bool_false;
    return CNOR_OK;
}
