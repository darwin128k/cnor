/**
 * @file
 * @brief Architecture-independent stackful execution state.
 */
#ifndef CNOR_TASK_STACK_STATE_H
#define CNOR_TASK_STACK_STATE_H

#include "cnor/task/stack/backend.h"
#include "cnor/task/entry.h"
#include "cnor/task/result.h"
#include "cnor/types/boolean.h"

/**
 * @brief One task and its borrowed native execution contexts.
 */
struct cnor_stack_task
{
    /**
     * @brief Borrowed native operations.
     */
    const cnor_stack_backend_t *backend;
    /**
     * @brief Writable native task context.
     */
    void *task_context;
    /**
     * @brief Writable native caller context.
     */
    void *host_context;
    /**
     * @brief Portable task entry.
     */
    cnor_task_entry_fn_t entry;
    /**
     * @brief Borrowed task argument.
     */
    void *argument;
    /**
     * @brief Portable task controls.
     */
    cnor_task_control_t control;
    /**
     * @brief Most recent execution outcome.
     */
    cnor_task_result_t result;
    /**
     * @brief Whether the task is currently resumed by the caller.
     */
    cnor_bool_t active;
};
/**
 * @brief Alias for portable stackful execution state.
 */
typedef struct cnor_stack_task cnor_stack_task_t;

#endif /* CNOR_TASK_STACK_STATE_H */
