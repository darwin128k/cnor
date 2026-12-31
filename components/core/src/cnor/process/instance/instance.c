/**
 * @file
 * @brief Reuse existing scheduling policies and release resources only after native return.
 */
#include "cnor/process/instance.h"
#include "cnor/scheduler.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_bool_t
cnor_process_instance_init(cnor_process_instance_t *instance, cnor_process_pages_t *pages,
                           const cnor_process_image_t *image,
                           const cnor_process_instance_config_t *config)
{
    if (!instance || !pages || !pages->count || !image || image->space != pages->space ||
        !image->native || !image->continuation || !image->entry || !image->stack ||
        image->interrupt || !cnor_process_pages_owns(pages, image->entry) ||
        !cnor_process_pages_owns(pages, image->stack - 1u) || !config || !config->cpu ||
        config->cpu->active == image->native || !config->calls || !config->enter)
    {
        return lh_bool_false;
    }
    instance->image = *image;
    instance->pages = pages;
    instance->config = *config;
    lh_bool_t ok;
    if (config->ticks)
    {
        ok = cnor_process_preempt_init(&instance->execution.preemptive, config->cpu,
                                       &instance->image, config->calls, config->enter,
                                       config->ticks);
    }
    else
    {
        ok = cnor_process_task_init(&instance->execution.cooperative, config->cpu, &instance->image,
                                    config->calls, config->enter);
    }
    if (!ok)
    {
        return lh_bool_false;
    }
    instance->finished = lh_bool_false;
    instance->reaped = lh_bool_false;
    instance->scheduler = lh_null;
    instance->detached = lh_bool_false;
    return lh_bool_true;
}

/**
 * @brief Obtain writable native session only from the selected execution union member.
 * @param[in,out] instance Initialized instance.
 * @return Borrowed writable session.
 */
static cnor_process_session_t *
session_of(cnor_process_instance_t *instance)
{
    return instance->config.ticks ? &instance->execution.preemptive.task.session
                                  : &instance->execution.cooperative.session;
}

lh_bool_t
cnor_process_instance_register(cnor_process_instance_t *instance, cnor_scheduler_t *scheduler)
{
    if (!instance || instance->finished || instance->scheduler ||
        session_of(instance)->outcome != CNOR_PROCESS_IDLE ||
        !cnor_scheduler_add(scheduler, cnor_process_instance_resume, instance))
    {
        return lh_bool_false;
    }
    instance->scheduler = scheduler;
    return lh_bool_true;
}

lh_bool_t
cnor_process_instance_unregister(cnor_process_instance_t *instance)
{
    if (!instance || !instance->finished)
    {
        return lh_bool_false;
    }
    if (!instance->scheduler)
    {
        return lh_bool_true;
    }
    if (!cnor_scheduler_remove(instance->scheduler, cnor_process_instance_resume, instance))
    {
        return lh_bool_false;
    }
    instance->scheduler = lh_null;
    return lh_bool_true;
}

lh_bool_t
cnor_process_instance_cancel(cnor_process_instance_t *instance)
{
    if (!instance)
    {
        return lh_bool_false;
    }
    cnor_process_session_t *session = session_of(instance);
    if (instance->finished)
    {
        return session->outcome == CNOR_PROCESS_CANCELLED &&
               cnor_process_instance_unregister(instance) && cnor_process_instance_reap(instance);
    }
    if (instance->config.cpu->active == instance->image.native ||
        session->outcome == CNOR_PROCESS_RUNNING)
    {
        return lh_bool_false;
    }
    if (instance->scheduler &&
        !cnor_scheduler_cancel(instance->scheduler, cnor_process_instance_resume, instance))
    {
        /* A rejected backend disposition can already have made the slot terminal. */
        if (!cnor_scheduler_remove(instance->scheduler, cnor_process_instance_resume, instance))
        {
            return lh_bool_false;
        }
        instance->scheduler = lh_null;
    }
    session->outcome = CNOR_PROCESS_CANCELLED;
    session->image = lh_null;
    session->calls = lh_null;
    instance->finished = lh_bool_true;
    return cnor_process_instance_unregister(instance) && cnor_process_instance_reap(instance);
}

const cnor_process_session_t *
cnor_process_instance_session(const cnor_process_instance_t *instance)
{
    if (!instance)
    {
        return lh_null;
    }
    return instance->config.ticks ? &instance->execution.preemptive.task.session
                                  : &instance->execution.cooperative.session;
}

lh_bool_t
cnor_process_instance_reap(cnor_process_instance_t *instance)
{
    if (!instance || !instance->finished)
    {
        return lh_bool_false;
    }
    if (instance->reaped)
    {
        return lh_bool_true;
    }
    if (instance->config.cpu->active == instance->image.native ||
        cnor_process_instance_session(instance)->outcome == CNOR_PROCESS_RUNNING ||
        (cnor_process_instance_session(instance)->outcome == CNOR_PROCESS_CANCELLED &&
         instance->scheduler))
    {
        return lh_bool_false;
    }
    if (!instance->detached)
    {
        if (instance->config.detach &&
            !instance->config.detach(instance->config.context, &instance->image))
        {
            return lh_bool_false;
        }
        instance->detached = lh_bool_true;
    }
    if (!cnor_process_pages_release(instance->pages))
    {
        return lh_bool_false;
    }
    if (instance->config.reclaim &&
        !instance->config.reclaim(instance->config.context, &instance->image))
    {
        return lh_bool_false;
    }
    instance->reaped = lh_bool_true;
    return lh_bool_true;
}

cnor_task_result_t
cnor_process_instance_resume(void *context)
{
    cnor_process_instance_t *instance = context;
    if (!instance || instance->finished)
    {
        return CNOR_TASK_ERROR;
    }
    cnor_task_result_t result = instance->config.ticks
                                    ? cnor_process_preempt_resume(&instance->execution.preemptive)
                                    : cnor_process_task_resume(&instance->execution.cooperative);
    if (result == CNOR_TASK_YIELDED || result == CNOR_TASK_BLOCKED)
    {
        return result;
    }
    instance->finished = lh_bool_true;
    return cnor_process_instance_reap(instance) && result == CNOR_TASK_FINISHED ? CNOR_TASK_FINISHED
                                                                                : CNOR_TASK_ERROR;
}
