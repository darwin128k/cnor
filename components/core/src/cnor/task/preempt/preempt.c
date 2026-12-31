/**
 * @file
 * @brief Share preemption session policy across native IRQ and stack backends.
 */
#include "cnor/task/preempt.h"
#include "cnor/scheduler.h"
#include "cnor/task/stack.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Voluntarily suspend a preemptible task with a masked transition.
 * @param[in,out] context Current preemptible task.
 * @return true after resumption, false for invalid state.
 */
static lh_bool_t
voluntary_yield(void *context)
{
    cnor_preempt_task_t *task = context;
    if (!task->session->mask->enabled())
    {
        return lh_bool_false;
    }
    task->session->mask->disable();
    lh_bool_t ok = task->execution.control.yield(task->execution.control.context);
    task->session->mask->enable();
    return ok;
}

/**
 * @brief Register and suspend a waiting task in one masked transition.
 * @param[in,out] context Current preemptible task.
 * @param[in,out] event Scheduler-associated binary event.
 * @return true after notification delivery, false on invalid state.
 */
static lh_bool_t
wait_event(void *context, cnor_event_t *event)
{
    cnor_preempt_task_t *task = context;
    if (!task->scheduler || !task->session->mask->enabled())
    {
        return lh_bool_false;
    }
    task->session->mask->disable();
    cnor_scheduler_wait_result_t result = cnor_scheduler_wait(task->scheduler, event);
    lh_bool_t ok =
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
static lh_bool_t
signal_event(void *context, cnor_event_t *event)
{
    cnor_preempt_task_t *task = context;
    if (!task->scheduler || !task->session->mask->enabled())
    {
        return lh_bool_false;
    }
    task->session->mask->disable();
    lh_bool_t ok = cnor_scheduler_signal(task->scheduler, event);
    task->session->mask->enable();
    return ok;
}

/**
 * @brief Enable interrupt delivery only while executing task code.
 * @param[in,out] context Current preemptible task.
 * @param[in] control Underlying stackful controls, not exposed to the task.
 * @return Task entry result with IRQ delivery masked.
 */
static lh_bool_t
run_entry(void *context, const cnor_task_control_t *control)
{
    (void)control;
    cnor_preempt_task_t *task = context;
    cnor_task_control_t safe_control = {voluntary_yield, task,
                                        task->scheduler ? wait_event : lh_null,
                                        task->scheduler ? signal_event : lh_null};
    task->session->mask->enable();
    lh_bool_t ok = task->entry(task->argument, &safe_control);
    task->session->mask->disable();
    return ok;
}

lh_bool_t
cnor_preempt_init(cnor_preempt_session_t *session, const cnor_irq_mask_backend_t *mask,
                  lh_u32_t ticks)
{
    if (!session || !mask || !mask->enable || !mask->disable || !mask->enabled ||
        !cnor_quantum_init(&session->quantum, ticks))
    {
        return lh_bool_false;
    }
    session->mask = mask;
    session->current = lh_null;
    session->failed = lh_bool_false;
    return lh_bool_true;
}

lh_bool_t
cnor_preempt_task_init(cnor_preempt_task_t *task, cnor_preempt_session_t *session,
                       const cnor_stack_backend_t *backend, void *task_context, void *host_context,
                       void *stack, lh_usize_t size, cnor_task_entry_fn_t entry, void *argument)
{
    if (!task || !session || !entry || session->current ||
        !cnor_stack_task_init(&task->execution, backend, task_context, host_context, stack, size,
                              run_entry, task))
    {
        return lh_bool_false;
    }
    task->session = session;
    task->entry = entry;
    task->argument = argument;
    task->preemptions = 0;
    task->scheduler = lh_null;
    task->started = lh_bool_false;
    return lh_bool_true;
}

lh_bool_t
cnor_preempt_bind_wait(cnor_preempt_task_t *task, cnor_scheduler_t *scheduler)
{
    if (!task || !scheduler || task->scheduler || task->execution.active ||
        task->execution.result != CNOR_TASK_YIELDED || task->started)
    {
        return lh_bool_false;
    }
    task->scheduler = scheduler;
    return lh_bool_true;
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
    task->started = lh_bool_true;
    session->current = task;
    cnor_quantum_reset(&session->quantum);
    cnor_task_result_t result = cnor_stack_task_resume(&task->execution);
    session->current = lh_null;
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
        session->failed = lh_bool_true;
        return;
    }
    if (!cnor_quantum_tick(&session->quantum))
    {
        return;
    }
    cnor_preempt_task_t *task = session->current;
    if (task->preemptions < LH_USIZE_T_MAX)
    {
        ++task->preemptions;
    }
    if (!task->execution.control.yield(task->execution.control.context))
    {
        session->failed = lh_bool_true;
    }
}
