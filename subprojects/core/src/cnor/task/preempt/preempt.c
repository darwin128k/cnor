/**
 * @file
 * @brief Share preemption session policy across native IRQ and stack backends.
 */
#include "cnor/task/preempt.h"
#include "cnor/scheduler.h"
#include "cnor/task/stack.h"

/**
 * @brief Voluntarily suspend a preemptible task with a masked transition.
 * @param[in,out] context Current preemptible task.
 * @return true after resumption, false for invalid state.
 */
static bool
voluntary_yield(void *context)
{
    cnor_preempt_task_t *task = context;
    if (!task->session->mask->enabled())
    {
        return false;
    }
    task->session->mask->disable();
    bool ok = task->execution.control.yield(task->execution.control.context);
    task->session->mask->enable();
    return ok;
}

/**
 * @brief Register and suspend a waiting task in one masked transition.
 * @param[in,out] context Current preemptible task.
 * @param[in,out] event Scheduler-associated binary event.
 * @return true after notification delivery, false on invalid state.
 */
static bool
wait_event(void *context, cnor_event_t *event)
{
    cnor_preempt_task_t *task = context;
    if (!task->scheduler || !task->session->mask->enabled())
    {
        return false;
    }
    task->session->mask->disable();
    cnor_scheduler_wait_result_t result = cnor_scheduler_wait(task->scheduler, event);
    bool ok =
        result == CNOR_WAIT_READY || (result == CNOR_WAIT_BLOCKED &&
                                      cnor_stack_task_suspend(&task->execution, CNOR_TASK_BLOCKED));
    task->session->mask->enable();
    return ok;
}

/**
 * @brief Deliver an event with scheduler mutation serialized by interrupt masking.
 * @param[in,out] context Current preemptible task.
 * @param[in,out] event Scheduler-associated binary event.
 * @return true on delivery or pending notification.
 */
static bool
signal_event(void *context, cnor_event_t *event)
{
    cnor_preempt_task_t *task = context;
    if (!task->scheduler || !task->session->mask->enabled())
    {
        return false;
    }
    task->session->mask->disable();
    bool ok = cnor_scheduler_signal(task->scheduler, event);
    task->session->mask->enable();
    return ok;
}

/**
 * @brief Enable interrupt delivery only while executing task code.
 * @param[in,out] context Current preemptible task.
 * @param[in] control Underlying stackful controls, not exposed to the task.
 * @return Task entry result with IRQ delivery masked.
 */
static bool
run_entry(void *context, const cnor_task_control_t *control)
{
    (void)control;
    cnor_preempt_task_t *task = context;
    cnor_task_control_t safe_control = {voluntary_yield, task, task->scheduler ? wait_event : NULL,
                                        task->scheduler ? signal_event : NULL};
    task->session->mask->enable();
    bool ok = task->entry(task->argument, &safe_control);
    task->session->mask->disable();
    return ok;
}

bool
cnor_preempt_init(cnor_preempt_session_t *session, const cnor_irq_mask_backend_t *mask,
                  uint32_t ticks)
{
    if (!session || !mask || !mask->enable || !mask->disable || !mask->enabled ||
        !cnor_quantum_init(&session->quantum, ticks))
    {
        return false;
    }
    session->mask = mask;
    session->current = NULL;
    session->failed = false;
    return true;
}

bool
cnor_preempt_task_init(cnor_preempt_task_t *task, cnor_preempt_session_t *session,
                       const cnor_stack_backend_t *backend, void *task_context, void *host_context,
                       void *stack, size_t size, cnor_task_entry_fn_t entry, void *argument)
{
    if (!task || !session || !entry || session->current ||
        !cnor_stack_task_init(&task->execution, backend, task_context, host_context, stack, size,
                              run_entry, task))
    {
        return false;
    }
    task->session = session;
    task->entry = entry;
    task->argument = argument;
    task->preemptions = 0;
    task->scheduler = NULL;
    task->started = false;
    return true;
}

bool
cnor_preempt_bind_wait(cnor_preempt_task_t *task, cnor_scheduler_t *scheduler)
{
    if (!task || !scheduler || task->scheduler || task->execution.active ||
        task->execution.result != CNOR_TASK_YIELDED || task->started)
    {
        return false;
    }
    task->scheduler = scheduler;
    return true;
}

cnor_task_result_t
cnor_preempt_resume(void *context)
{
    cnor_preempt_task_t *task = context;
    if (!task || task->session->current || task->session->failed || task->session->mask->enabled())
    {
        return CNOR_TASK_ERROR;
    }
    cnor_preempt_session_t *session = task->session;
    task->started = true;
    session->current = task;
    cnor_quantum_reset(&session->quantum);
    cnor_task_result_t result = cnor_stack_task_resume(&task->execution);
    session->current = NULL;
    return session->failed ? CNOR_TASK_ERROR : result;
}

void
cnor_preempt_tick(void *context)
{
    cnor_preempt_session_t *session = context;
    if (!session || !session->current || session->failed)
    {
        return;
    }
    if (session->mask->enabled())
    {
        session->failed = true;
        return;
    }
    if (!cnor_quantum_tick(&session->quantum))
    {
        return;
    }
    cnor_preempt_task_t *task = session->current;
    if (task->preemptions < SIZE_MAX)
    {
        ++task->preemptions;
    }
    if (!task->execution.control.yield(task->execution.control.context))
    {
        session->failed = true;
    }
}
