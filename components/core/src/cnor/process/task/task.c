/**
 * @file
 * @brief Compose user execution with the task resume contract.
 */
#include "cnor/process/task.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_process_task_init(cnor_process_task_t *task, cnor_space_t *cpu,
                       const cnor_process_image_t *image, cnor_syscall_t *calls,
                       cnor_process_enter_fn_t enter)
{
    if (!task || !cpu || !image || !image->continuation || !calls || !enter)
    {
        return CNOR_FALSE;
    }
    task->cpu = cpu;
    task->image = image;
    task->calls = calls;
    task->enter = enter;
    return cnor_process_init(&task->session);
}

cnor_task_result_t
cnor_process_task_resume(void *context)
{
    cnor_process_task_t *task = context;
    if (!task || task->session.outcome == CNOR_PROCESS_EXITED ||
        task->session.outcome == CNOR_PROCESS_FAULTED ||
        !cnor_process_run(&task->session, task->cpu, task->image, task->calls, task->enter))
    {
        return CNOR_TASK_ERROR;
    }
    switch (task->session.outcome)
    {
    case CNOR_PROCESS_SUSPENDED:
        return CNOR_TASK_YIELDED;
    case CNOR_PROCESS_BLOCKED:
        return CNOR_TASK_BLOCKED;
    case CNOR_PROCESS_EXITED:
    case CNOR_PROCESS_FAULTED:
        return CNOR_TASK_FINISHED;
    default:
        return CNOR_TASK_ERROR;
    }
}
