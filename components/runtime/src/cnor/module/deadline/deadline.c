/**
 * @file deadline.c
 * @brief Compose one-shot deadline dispatch with an explicit module lifetime lease.
 */
#include "cnor/module/deadline.h"
#include "cnor/time/deadline.h"
#include "lh/core/null.h"

/**
 * @brief Release a detached binding, retaining it if release fails.
 * @param[in,out] binding Stable binding with no pending or running callback.
 * @return CNOR_OK after full release, CNOR_RELEASE_FAILED for retry.
 */
static cnor_status_t
release(cnor_module_deadline_t *binding)
{
    if (!cnor_module_runtime_release(binding->runtime, &binding->lease))
    {
        return CNOR_RELEASE_FAILED;
    }
    binding->self = lh_null;
    binding->runtime = lh_null;
    binding->queue = lh_null;
    binding->handler = lh_null;
    binding->context = lh_null;
    binding->registered = lh_bool_false;
    binding->running = lh_bool_false;
    return CNOR_OK;
}

/**
 * @brief Resident trampoline holds the lease through the module callback.
 * The queue has already removed the exact registration before dispatch.
 * @param[in,out] context Stable pinned deadline binding.
 * @param[in] now Current logical time in delivered timer ticks.
 */
static void
deliver(void *context, lh_u64_t now)
{
    cnor_module_deadline_t *binding = context;
    binding->registered = lh_bool_false;
    binding->running = lh_bool_true;
    binding->handler(binding->context, now);
    binding->running = lh_bool_false;
    /* No module code is invoked by release. Retain ownership on failure. */
    (void)release(binding);
}

cnor_status_t
cnor_module_deadline_schedule(cnor_module_deadline_t *binding, cnor_module_runtime_t *runtime,
                              lh_u32_t module, cnor_deadline_queue_t *queue, lh_u64_t delay,
                              cnor_deadline_handler_fn_t handler, void *context)
{
    if (!binding || !runtime || !module || !queue || !queue->slots || !queue->capacity || !delay ||
        !handler || (binding->self && binding->self != binding))
    {
        return CNOR_INVALID;
    }
    if (binding->self || lh_ref_set_ref_get_owner(&binding->lease.reference) || queue->dispatching)
    {
        return CNOR_BUSY;
    }
    if (!cnor_module_runtime_acquire(runtime, module, &binding->lease))
    {
        return CNOR_DEPENDENCY;
    }
    binding->self = binding;
    binding->runtime = runtime;
    binding->queue = queue;
    binding->handler = handler;
    binding->context = context;
    binding->registered = lh_bool_false;
    binding->running = lh_bool_false;
    if (!cnor_deadline_schedule(queue, delay, deliver, binding))
    {
        return release(binding) == CNOR_OK ? CNOR_START_FAILED : CNOR_RELEASE_FAILED;
    }
    binding->registered = lh_bool_true;
    return CNOR_OK;
}

cnor_status_t
cnor_module_deadline_cancel(cnor_module_deadline_t *binding)
{
    if (!binding || (binding->self && binding->self != binding))
    {
        return CNOR_INVALID;
    }
    if (!binding->self)
    {
        return lh_ref_set_ref_get_owner(&binding->lease.reference) ? CNOR_INVALID : CNOR_OK;
    }
    if (binding->running || binding->queue->dispatching)
    {
        return CNOR_BUSY;
    }
    if (binding->registered)
    {
        if (!cnor_deadline_cancel(binding->queue, deliver, binding))
        {
            return CNOR_INVALID;
        }
        binding->registered = lh_bool_false;
    }
    return release(binding);
}
