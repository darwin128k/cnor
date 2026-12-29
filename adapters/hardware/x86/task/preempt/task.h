/**
 * @file
 * @brief Native preemptible execution state layered over cooperative context switching.
 */
#ifndef CNOR_X86_PREEMPT_TASK_H
#define CNOR_X86_PREEMPT_TASK_H
#include <stddef.h>
#include "adapters/hardware/x86/task/state.h"
#include "adapters/hardware/x86/task/preempt/session.h"
#include "cnor/scheduler/state.h"

/**
 * @brief One preemptible task with a stable saved native context.
 */
struct cnor_x86_preempt_task
{
    /**
     * @brief Underlying independent stackful execution mechanism.
     */
    cnor_x86_task_t native;
    /**
     * @brief Borrowed single-CPU preemption session.
     */
    cnor_x86_preempt_session_t *session;
    /**
     * @brief Portable task entry.
     */
    cnor_task_entry_fn_t entry;
    /**
     * @brief Borrowed task argument.
     */
    void *argument;
    /**
     * @brief Number of IRQ-triggered suspensions, saturated at SIZE_MAX.
     */
    size_t preemptions;
    /**
     * @brief Optional borrowed scheduler enabling event wait/signal controls.
     */
    cnor_scheduler_t *scheduler;
};
/**
 * @brief Alias for the native preemptible task.
 */
typedef struct cnor_x86_preempt_task cnor_x86_preempt_task_t;
#endif
