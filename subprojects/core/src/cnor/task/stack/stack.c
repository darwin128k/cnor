/**
 * @file
 * @brief Shared stackful task lifecycle using a replaceable native context backend.
 */
#include "cnor/task/stack.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Voluntarily suspend the current task.
 * @param[in,out] context Current stackful task state.
 * @return true on later resumption, false otherwise.
 */
static cnor_bool_t
yield_task(void *context)
{
    return cnor_stack_task_suspend(context, CNOR_TASK_YIELDED);
}

/**
 * @brief Execute the portable task entry, then return to its suspended caller.
 * @param[in,out] context Current stackful execution state.
 *
 * Cannot return normally through a conforming native backend after completion.
 */
static void
bootstrap(void *context)
{
    cnor_stack_task_t *task = context;
    task->result =
        task->entry(task->argument, &task->control) ? CNOR_TASK_FINISHED : CNOR_TASK_ERROR;
    task->backend->switch_context(task->task_context, task->host_context);
}

cnor_bool_t
cnor_stack_task_init(cnor_stack_task_t *task, const cnor_stack_backend_t *backend,
                     void *task_context, void *host_context, void *stack, cnor_size_t size,
                     cnor_task_entry_fn_t entry, void *argument)
{
    if (!task || !backend || !backend->prepare || !backend->switch_context || !task_context ||
        !host_context || task_context == host_context || !stack || !size || !entry ||
        !backend->prepare(task_context, stack, size, bootstrap, task))
    {
        return CNOR_FALSE;
    }
    task->backend = backend;
    task->task_context = task_context;
    task->host_context = host_context;
    task->entry = entry;
    task->argument = argument;
    task->control.yield = yield_task;
    task->control.context = task;
    task->control.wait = CNOR_NULL;
    task->control.signal = CNOR_NULL;
    task->result = CNOR_TASK_YIELDED;
    task->active = CNOR_FALSE;
    return CNOR_TRUE;
}

cnor_task_result_t
cnor_stack_task_resume(void *context)
{
    cnor_stack_task_t *task = context;
    if (!task || task->active ||
        (task->result != CNOR_TASK_YIELDED && task->result != CNOR_TASK_BLOCKED))
    {
        return CNOR_TASK_ERROR;
    }
    task->result = CNOR_TASK_YIELDED;
    task->active = CNOR_TRUE;
    task->backend->switch_context(task->host_context, task->task_context);
    task->active = CNOR_FALSE;
    return task->result;
}

cnor_bool_t
cnor_stack_task_suspend(cnor_stack_task_t *task, cnor_task_result_t result)
{
    if (!task || !task->active || task->result != CNOR_TASK_YIELDED ||
        (result != CNOR_TASK_YIELDED && result != CNOR_TASK_BLOCKED))
    {
        return CNOR_FALSE;
    }
    task->result = result;
    task->backend->switch_context(task->task_context, task->host_context);
    return CNOR_TRUE;
}
