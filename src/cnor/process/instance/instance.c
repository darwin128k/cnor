/**
 * @file
 * @brief Reuse existing scheduling policies and release resources only after native return.
 */
#include "cnor/process/instance.h"

bool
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
        return false;
    }
    instance->image = *image;
    instance->pages = pages;
    instance->config = *config;
    bool ok;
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
        return false;
    }
    instance->finished = false;
    instance->reaped = false;
    return true;
}

const cnor_process_session_t *
cnor_process_instance_session(const cnor_process_instance_t *instance)
{
    if (!instance)
    {
        return NULL;
    }
    return instance->config.ticks ? &instance->execution.preemptive.task.session
                                  : &instance->execution.cooperative.session;
}

bool
cnor_process_instance_reap(cnor_process_instance_t *instance)
{
    if (!instance || !instance->finished)
    {
        return false;
    }
    if (instance->reaped)
    {
        return true;
    }
    if (instance->config.cpu->active == instance->image.native ||
        cnor_process_instance_session(instance)->outcome == CNOR_PROCESS_RUNNING ||
        !cnor_process_pages_release(instance->pages))
    {
        return false;
    }
    if (instance->config.reclaim &&
        !instance->config.reclaim(instance->config.context, &instance->image))
    {
        return false;
    }
    instance->reaped = true;
    return true;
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
    instance->finished = true;
    return cnor_process_instance_reap(instance) && result == CNOR_TASK_FINISHED ? CNOR_TASK_FINISHED
                                                                                : CNOR_TASK_ERROR;
}
