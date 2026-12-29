/**
 * @file
 * @brief Suspend an acknowledged native IRQ frame using the independent stack switch.
 */
#include "adapters/hardware/x86/task/preempt.h"
#include "adapters/hardware/x86/task/task.h"
#include "adapters/hardware/x86/interrupt/mask.h"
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
    cnor_x86_preempt_task_t *task = context;
    if (!cnor_x86_interrupt_enabled())
    {
        return false;
    }
    cnor_x86_interrupt_disable();
    bool ok = task->native.execution.control.yield(task->native.execution.control.context);
    cnor_x86_interrupt_enable();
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
    cnor_x86_preempt_task_t *task = context;
    if (!task->scheduler || !cnor_x86_interrupt_enabled())
    {
        return false;
    }
    cnor_x86_interrupt_disable();
    cnor_scheduler_wait_result_t result = cnor_scheduler_wait(task->scheduler, event);
    bool ok = result == CNOR_WAIT_READY ||
              (result == CNOR_WAIT_BLOCKED &&
               cnor_stack_task_suspend(&task->native.execution, CNOR_TASK_BLOCKED));
    cnor_x86_interrupt_enable();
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
    cnor_x86_preempt_task_t *task = context;
    if (!task->scheduler || !cnor_x86_interrupt_enabled())
    {
        return false;
    }
    cnor_x86_interrupt_disable();
    bool ok = cnor_scheduler_signal(task->scheduler, event);
    cnor_x86_interrupt_enable();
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
    cnor_x86_preempt_task_t *task = context;
    cnor_task_control_t safe_control = {voluntary_yield, task, task->scheduler ? wait_event : NULL,
                                        task->scheduler ? signal_event : NULL};
    cnor_x86_interrupt_enable();
    bool ok = task->entry(task->argument, &safe_control);
    cnor_x86_interrupt_disable();
    return ok;
}

bool
cnor_x86_preempt_init(cnor_x86_preempt_session_t *session, uint32_t ticks)
{
    if (!session || !cnor_quantum_init(&session->quantum, ticks))
    {
        return false;
    }
    session->current = NULL;
    session->failed = false;
    return true;
}

bool
cnor_x86_preempt_task_init(cnor_x86_preempt_task_t *task, cnor_x86_preempt_session_t *session,
                           void *stack, size_t size, cnor_task_entry_fn_t entry, void *argument)
{
    if (!task || !session || !entry || session->current ||
        !cnor_x86_task_init(&task->native, stack, size, run_entry, task))
    {
        return false;
    }
    task->session = session;
    task->entry = entry;
    task->argument = argument;
    task->preemptions = 0;
    task->scheduler = NULL;
    return true;
}

bool
cnor_x86_preempt_bind_wait(cnor_x86_preempt_task_t *task, cnor_scheduler_t *scheduler)
{
    if (!task || !scheduler || task->scheduler || task->native.execution.active ||
        task->native.execution.result != CNOR_TASK_YIELDED || task->native.host.stack)
    {
        return false;
    }
    task->scheduler = scheduler;
    return true;
}

cnor_task_result_t
cnor_x86_preempt_resume(void *context)
{
    cnor_x86_preempt_task_t *task = context;
    if (!task || task->session->current || task->session->failed || cnor_x86_interrupt_enabled())
    {
        return CNOR_TASK_ERROR;
    }
    cnor_x86_preempt_session_t *session = task->session;
    session->current = task;
    cnor_quantum_reset(&session->quantum);
    cnor_task_result_t result = cnor_stack_task_resume(&task->native.execution);
    session->current = NULL;
    return session->failed ? CNOR_TASK_ERROR : result;
}

void
cnor_x86_preempt_tick(void *context)
{
    cnor_x86_preempt_session_t *session = context;
    if (!session || !session->current || session->failed || !cnor_quantum_tick(&session->quantum))
    {
        return;
    }
    cnor_x86_preempt_task_t *task = session->current;
    if (task->preemptions < SIZE_MAX)
    {
        ++task->preemptions;
    }
    if (!task->native.execution.control.yield(task->native.execution.control.context))
    {
        session->failed = true;
    }
}
