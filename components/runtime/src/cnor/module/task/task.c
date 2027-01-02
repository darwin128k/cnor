/**
 * @file task.c
 * @brief Compose scheduler registration with an explicit module lifetime lease.
 */
#include "cnor/module/task.h"
#include "cnor/scheduler.h"
#include "lh/core/null.h"

cnor_status_t
cnor_module_task_add(cnor_module_task_t *binding, cnor_module_runtime_t *runtime, lh_u32_t module,
                     cnor_scheduler_t *scheduler, cnor_task_resume_fn_t resume, void *context)
{
    if (!binding || !runtime || !module || !scheduler || !scheduler->slots ||
        !scheduler->capacity || scheduler->count > scheduler->capacity || !resume ||
        (binding->self && binding->self != binding))
    {
        return CNOR_INVALID;
    }
    if (binding->self || lh_ref_set_ref_get_owner(&binding->lease.reference) || scheduler->busy)
    {
        return CNOR_BUSY;
    }
    if (!cnor_module_runtime_acquire(runtime, module, &binding->lease))
    {
        return CNOR_DEPENDENCY;
    }
    binding->self = binding;
    binding->runtime = runtime;
    binding->registered = lh_bool_false;
    if (!cnor_scheduler_add(scheduler, resume, context))
    {
        return cnor_module_task_release(binding) == CNOR_OK ? CNOR_BUSY : CNOR_RELEASE_FAILED;
    }
    binding->scheduler = scheduler;
    binding->resume = resume;
    binding->context = context;
    binding->registered = lh_bool_true;
    return CNOR_OK;
}

cnor_status_t
cnor_module_task_detach(cnor_module_task_t *binding)
{
    if (!binding || (binding->self && binding->self != binding) ||
        (!binding->self && lh_ref_set_ref_get_owner(&binding->lease.reference)))
    {
        return CNOR_INVALID;
    }
    if (!binding->registered)
    {
        return CNOR_OK;
    }
    if (!binding->self || !binding->scheduler || !binding->resume)
    {
        return CNOR_INVALID;
    }
    if (!cnor_scheduler_remove(binding->scheduler, binding->resume, binding->context))
    {
        return CNOR_BUSY;
    }
    binding->registered = lh_bool_false;
    binding->scheduler = lh_null;
    binding->resume = lh_null;
    binding->context = lh_null;
    return CNOR_OK;
}

cnor_status_t
cnor_module_task_cancel(cnor_module_task_t *binding)
{
    /* A completed, failed or already cancelled task needs only removal. */
    cnor_status_t result = cnor_module_task_detach(binding);
    if (result != CNOR_BUSY)
    {
        return result;
    }
    if (!cnor_scheduler_cancel(binding->scheduler, binding->resume, binding->context))
    {
        return CNOR_BUSY;
    }
    return cnor_module_task_detach(binding);
}

cnor_status_t
cnor_module_task_release(cnor_module_task_t *binding)
{
    if (!binding || (binding->self && binding->self != binding) ||
        (!binding->self && lh_ref_set_ref_get_owner(&binding->lease.reference)))
    {
        return CNOR_INVALID;
    }
    if (binding->registered)
    {
        return CNOR_BUSY;
    }
    if (!binding->self)
    {
        return CNOR_OK;
    }
    if (!cnor_module_runtime_release(binding->runtime, &binding->lease))
    {
        return CNOR_RELEASE_FAILED;
    }
    binding->self = lh_null;
    binding->runtime = lh_null;
    binding->scheduler = lh_null;
    binding->resume = lh_null;
    binding->context = lh_null;
    binding->registered = lh_bool_false;
    return CNOR_OK;
}
