/**
 * @file
 * @brief Shared stackful task lifecycle using a replaceable native context backend.
 */
#include "cnor/task/stack.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Voluntarily suspend the current task.
 * @param[in,out] context Current stackful task state.
 * @return true on later resumption, false otherwise.
 */
static lh_bool_t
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

lh_bool_t
cnor_stack_task_init(cnor_stack_task_t *task, const cnor_stack_backend_t *backend,
                     void *task_context, void *host_context, void *stack, lh_usize_t size,
                     cnor_task_entry_fn_t entry, void *argument)
{
    if (!task || !backend || !backend->prepare || !backend->switch_context || !task_context ||
        !host_context || task_context == host_context || !stack || !size || !entry ||
        !backend->prepare(task_context, stack, size, bootstrap, task))
    {
        return lh_bool_false;
    }
    task->backend = backend;
    task->task_context = task_context;
    task->host_context = host_context;
    task->entry = entry;
    task->argument = argument;
    task->control.yield = yield_task;
    task->control.context = task;
    task->control.wait = lh_null;
    task->control.signal = lh_null;
    task->result = CNOR_TASK_YIELDED;
    task->active = lh_bool_false;
    return lh_bool_true;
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
    task->active = lh_bool_true;
    task->backend->switch_context(task->host_context, task->task_context);
    task->active = lh_bool_false;
    return task->result;
}

lh_bool_t
cnor_stack_task_suspend(cnor_stack_task_t *task, cnor_task_result_t result)
{
    if (!task || !task->active || task->result != CNOR_TASK_YIELDED ||
        (result != CNOR_TASK_YIELDED && result != CNOR_TASK_BLOCKED))
    {
        return lh_bool_false;
    }
    task->result = result;
    task->backend->switch_context(task->task_context, task->host_context);
    return lh_bool_true;
}
