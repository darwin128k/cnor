/**
 * @file
 * @brief Suspend an acknowledged native IRQ frame using the independent stack switch.
 */
#include "adapters/hardware/x86/task/preempt.h"
#include "adapters/hardware/x86/task/task.h"
#include "adapters/hardware/x86/interrupt/mask.h"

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
    bool ok = task->native.control.yield(task->native.control.context);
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
    cnor_task_control_t safe_control = {voluntary_yield, task};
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
    cnor_task_result_t result = cnor_x86_task_resume(&task->native);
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
    if (!task->native.control.yield(task->native.control.context))
    {
        session->failed = true;
    }
}
