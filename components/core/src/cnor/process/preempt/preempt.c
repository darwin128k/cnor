/**
 * @file
 * @brief Reuse logical quantum accounting for isolated user mode.
 */
#include "cnor/process/preempt.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/limits.h"
#include "lh/types/boolean.h"

/**
 * @brief Account for one acknowledged timer interrupt.
 * @param[in,out] context Trusted process preemption state.
 * @return true only when the interval expires.
 */
static lh_bool_t
tick(void *context)
{
    cnor_process_preempt_t *task = context;
    if (!cnor_quantum_tick(&task->quantum))
    {
        return LH_FALSE;
    }
    if (task->preemptions < LH_SIZE_MAX)
    {
        ++task->preemptions;
    }
    return LH_TRUE;
}

lh_bool_t
cnor_process_preempt_init(cnor_process_preempt_t *task, cnor_space_t *cpu,
                          const cnor_process_image_t *image, cnor_syscall_t *calls,
                          cnor_process_enter_fn_t enter, lh_uint32_t ticks)
{
    if (!task || !image || image->interrupt || !cnor_quantum_init(&task->quantum, ticks))
    {
        return LH_FALSE;
    }
    task->image = *image;
    task->image.interrupt = tick;
    task->image.interrupt_context = task;
    task->preemptions = 0;
    return cnor_process_task_init(&task->task, cpu, &task->image, calls, enter);
}

cnor_task_result_t
cnor_process_preempt_resume(void *context)
{
    cnor_process_preempt_t *task = context;
    if (!task)
    {
        return CNOR_TASK_ERROR;
    }
    cnor_quantum_reset(&task->quantum);
    return cnor_process_task_resume(&task->task);
}
