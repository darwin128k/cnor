/**
 * @file
 * @brief Keep launch jobs apart from the task list until no task is running.
 */
#include "cnor/sys/process/launch.h"
#include "cnor/process/instance.h"
#include "cnor/scheduler.h"
#include "cnor/event.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Make a job available again.
 * @param[out] job Job without a live process and without a waiter.
 */
static void
clear(cnor_sys_process_launch_job_t *job)
{
    job->status = CNOR_SYS_PROCESS_LAUNCH_FREE;
    job->token = 0;
    job->owner = lh_null;
    job->path = lh_null;
    job->rights = lh_null;
    job->argument[0] = '\0';
    job->instance = lh_null;
    job->code = 0;
    (void)cnor_event_init(&job->event);
}

/**
 * @brief Tell whether the program of a job has ended.
 * @param[in] job Job in use.
 * @return true in every final state.
 */
static lh_bool_t
ended(const cnor_sys_process_launch_job_t *job)
{
    return job->status != CNOR_SYS_PROCESS_LAUNCH_REQUESTED &&
           job->status != CNOR_SYS_PROCESS_LAUNCH_LIVE;
}

/**
 * @brief Find a job of one requester for modification.
 * @param[in] launch Launcher, may be NULL.
 * @param[in] owner Identity of the requester.
 * @param[in] token Untrusted token.
 * @return Job in use, or NULL.
 */
static cnor_sys_process_launch_job_t *
job_of(const cnor_sys_process_launch_t *launch, const void *owner, lh_u32_t token)
{
    if (launch && owner && token)
    {
        for (lh_usize_t i = 0; i < launch->capacity; ++i)
        {
            if (launch->jobs[i].token == token && launch->jobs[i].owner == owner)
            {
                return &launch->jobs[i];
            }
        }
    }
    return lh_null;
}

lh_bool_t
cnor_sys_process_launch_init(cnor_sys_process_launch_t *launch, cnor_scheduler_t *scheduler,
                             cnor_sys_process_launch_job_t *jobs, lh_usize_t capacity,
                             cnor_sys_process_launch_start_fn_t start, void *context)
{
    if (!launch || !scheduler || !jobs || !capacity || !start)
    {
        return lh_bool_false;
    }
    launch->scheduler = scheduler;
    launch->jobs = jobs;
    launch->capacity = capacity;
    launch->start = start;
    launch->context = context;
    launch->next = 1u;
    for (lh_usize_t i = 0; i < capacity; ++i)
    {
        clear(&jobs[i]);
    }
    return lh_bool_true;
}

/**
 * @brief Copy a terminated argument into its job.
 * @param[out] target Job storage.
 * @param[in] argument Terminated text, or NULL.
 * @return false if the text does not fit.
 */
static lh_bool_t
copy_argument(char *target, const char *argument)
{
    lh_usize_t i = 0;
    while (argument && argument[i])
    {
        if (i + 1u == CNOR_SYS_PROCESS_LAUNCH_ARGUMENT_BYTES)
        {
            return lh_bool_false;
        }
        target[i] = argument[i];
        ++i;
    }
    target[i] = '\0';
    return lh_bool_true;
}

lh_u32_t
cnor_sys_process_launch_request(cnor_sys_process_launch_t *launch, const void *owner,
                                const char *path, const char *argument, const void *rights)
{
    if (!launch || !owner || !path || !launch->next)
    {
        return 0;
    }
    for (lh_usize_t i = 0; i < launch->capacity; ++i)
    {
        cnor_sys_process_launch_job_t *job = &launch->jobs[i];
        if (job->status == CNOR_SYS_PROCESS_LAUNCH_FREE)
        {
            if (!copy_argument(job->argument, argument))
            {
                return 0;
            }
            job->status = CNOR_SYS_PROCESS_LAUNCH_REQUESTED;
            job->token = launch->next++;
            job->owner = owner;
            job->path = path;
            job->rights = rights;
            return job->token;
        }
    }
    return 0;
}

const cnor_sys_process_launch_job_t *
cnor_sys_process_launch_find(const cnor_sys_process_launch_t *launch, const void *owner,
                             lh_u32_t token)
{
    return job_of(launch, owner, token);
}

cnor_scheduler_wait_result_t
cnor_sys_process_launch_wait(cnor_sys_process_launch_t *launch, const void *owner, lh_u32_t token)
{
    cnor_sys_process_launch_job_t *job = job_of(launch, owner, token);
    if (!job)
    {
        return CNOR_WAIT_ERROR;
    }
    return ended(job) ? CNOR_WAIT_READY : cnor_scheduler_wait(launch->scheduler, &job->event);
}

lh_bool_t
cnor_sys_process_launch_forget(cnor_sys_process_launch_t *launch, const void *owner, lh_u32_t token)
{
    cnor_sys_process_launch_job_t *job = job_of(launch, owner, token);
    if (!job || !ended(job))
    {
        return lh_bool_false;
    }
    clear(job);
    return lh_bool_true;
}

lh_bool_t
cnor_sys_process_launch_abandon(cnor_sys_process_launch_t *launch, const void *owner)
{
    if (!launch || !owner)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < launch->capacity; ++i)
    {
        cnor_sys_process_launch_job_t *job = &launch->jobs[i];
        if (job->owner != owner)
        {
            continue;
        }
        if (job->status == CNOR_SYS_PROCESS_LAUNCH_LIVE)
        {
            job->owner = lh_null;
        }
        else
        {
            clear(job);
        }
    }
    return lh_bool_true;
}

/**
 * @brief Record the end of a program and wake its waiter.
 * @param[in,out] launch Launcher between intervals.
 * @param[in,out] job Job whose process is gone or was never created.
 * @param[in] status Final state.
 * @param[in] code Exit code, zero unless the program exited.
 */
static void
finish(cnor_sys_process_launch_t *launch, cnor_sys_process_launch_job_t *job,
       cnor_sys_process_launch_status_t status, lh_u32_t code)
{
    if (!job->owner)
    {
        clear(job);
        return;
    }
    job->status = status;
    job->code = code;
    job->instance = lh_null;
    (void)cnor_scheduler_signal(launch->scheduler, &job->event);
}

/**
 * @brief Translate the outcome of an ended process and finish its job.
 * @param[in,out] launch Launcher between intervals.
 * @param[in,out] job Live job whose process was reaped and unregistered.
 */
static void
record(cnor_sys_process_launch_t *launch, cnor_sys_process_launch_job_t *job)
{
    const cnor_process_session_t *session = cnor_process_instance_session(job->instance);
    switch (session->outcome)
    {
    case CNOR_PROCESS_EXITED:
        finish(launch, job, CNOR_SYS_PROCESS_LAUNCH_EXITED, session->exit_code);
        break;
    case CNOR_PROCESS_FAULTED:
        finish(launch, job, CNOR_SYS_PROCESS_LAUNCH_FAULTED, 0);
        break;
    case CNOR_PROCESS_CANCELLED:
        finish(launch, job, CNOR_SYS_PROCESS_LAUNCH_CANCELLED, 0);
        break;
    default:
        finish(launch, job, CNOR_SYS_PROCESS_LAUNCH_FAILED, 0);
        break;
    }
}

lh_bool_t
cnor_sys_process_launch_serve(cnor_sys_process_launch_t *launch)
{
    if (!launch || launch->scheduler->busy)
    {
        return lh_bool_false;
    }
    lh_bool_t clean, changed;
    do
    {
        clean = lh_bool_true;
        changed = lh_bool_false;
        for (lh_usize_t i = 0; i < launch->capacity; ++i)
        {
            cnor_sys_process_launch_job_t *job = &launch->jobs[i];
            if (job->status == CNOR_SYS_PROCESS_LAUNCH_REQUESTED)
            {
                job->instance =
                    launch->start(launch->context, i, job->path, job->argument, job->rights);
                job->path = lh_null;
                job->rights = lh_null;
                if (job->instance)
                {
                    job->status = CNOR_SYS_PROCESS_LAUNCH_LIVE;
                }
                else
                {
                    finish(launch, job, CNOR_SYS_PROCESS_LAUNCH_FAILED, 0);
                }
                changed = lh_bool_true;
            }
            else if (job->status == CNOR_SYS_PROCESS_LAUNCH_LIVE)
            {
                if (!job->owner && !job->instance->finished)
                {
                    (void)cnor_process_instance_cancel(job->instance);
                }
                if (job->instance->finished && cnor_process_instance_unregister(job->instance) &&
                    cnor_process_instance_reap(job->instance))
                {
                    /* The end of this process may have abandoned programs of its own. */
                    record(launch, job);
                    changed = lh_bool_true;
                }
                else if (job->instance->finished || !job->owner)
                {
                    clean = lh_bool_false;
                }
            }
        }
    } while (changed);
    return clean;
}
