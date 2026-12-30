/**
 * @file
 * @brief Portable preemptible task state.
 */
#ifndef CNOR_TASK_PREEMPT_STATE_H
#define CNOR_TASK_PREEMPT_STATE_H

#include "cnor/task/stack/state.h"
#include "cnor/task/preempt/session.h"
#include "cnor/scheduler/state.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Preemptible lifecycle layered on independent stackful execution.
 */
struct cnor_preempt_task
{
    /**
     * @brief Shared stackful execution state.
     */
    cnor_stack_task_t execution;
    /**
     * @brief Borrowed single-CPU session.
     */
    cnor_preempt_session_t *session;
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
    cnor_size_t preemptions;
    /**
     * @brief Optional scheduler for event controls.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Whether the task has ever been resumed.
     */
    cnor_bool_t started;
};
/**
 * @brief Alias for preemptible task state.
 */
typedef struct cnor_preempt_task cnor_preempt_task_t;

#endif /* CNOR_TASK_PREEMPT_STATE_H */
