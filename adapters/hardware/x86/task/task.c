/**
 * @file
 * @brief Stackful task execution at cooperative C call boundaries.
 */
#include "adapters/hardware/x86/task/task.h"
#include "adapters/hardware/x86/task/layout.h"

/**
 * @brief Suspend an executing task until the caller resumes it again.
 * @param[in,out] context Native task state.
 * @return true on later resumption, false for invalid state.
 */
static bool
yield_task(void *context)
{
    return cnor_x86_task_suspend(context, CNOR_TASK_YIELDED);
}

bool
cnor_x86_task_init(cnor_x86_task_t *task, void *stack, size_t size, cnor_task_entry_fn_t entry,
                   void *argument)
{
    uintptr_t base = (uintptr_t)stack;
    if (!task || !stack || !entry || size < CNOR_X86_TASK_STACK_MIN || size > UINTPTR_MAX - base)
    {
        return false;
    }
    uintptr_t top = (base + size) & ~(uintptr_t)(CNOR_X86_TASK_ALIGNMENT - 1u);
    if (top < base || top - base < CNOR_X86_TASK_STACK_MIN)
    {
        return false;
    }
    task->host.stack = 0;
    task->entry = entry;
    task->argument = argument;
    task->control.yield = yield_task;
    task->control.context = task;
    task->control.wait = NULL;
    task->control.signal = NULL;
    task->result = CNOR_TASK_YIELDED;
    task->active = false;
    cnor_x86_task_seed(&task->task, top, task);
    return true;
}

cnor_task_result_t
cnor_x86_task_resume(void *context)
{
    cnor_x86_task_t *task = context;
    if (!task || task->active ||
        (task->result != CNOR_TASK_YIELDED && task->result != CNOR_TASK_BLOCKED))
    {
        return CNOR_TASK_ERROR;
    }
    task->result = CNOR_TASK_YIELDED;
    task->active = true;
    cnor_x86_context_switch(&task->host, &task->task);
    task->active = false;
    return task->result;
}

bool
cnor_x86_task_suspend(cnor_x86_task_t *task, cnor_task_result_t result)
{
    if (!task || !task->active || task->result != CNOR_TASK_YIELDED ||
        (result != CNOR_TASK_YIELDED && result != CNOR_TASK_BLOCKED))
    {
        return false;
    }
    task->result = result;
    cnor_x86_context_switch(&task->task, &task->host);
    return true;
}

void
cnor_x86_task_bootstrap(cnor_x86_task_t *task)
{
    task->result =
        task->entry(task->argument, &task->control) ? CNOR_TASK_FINISHED : CNOR_TASK_ERROR;
    cnor_x86_context_switch(&task->task, &task->host);
}
