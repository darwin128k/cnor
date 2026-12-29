/**
 * @file
 * @brief Native stackful cooperative task state.
 */
#ifndef CNOR_X86_TASK_STATE_H
#define CNOR_X86_TASK_STATE_H
#include "adapters/hardware/x86/task/context.h"
#include "cnor/task/entry.h"
#include "cnor/task/result.h"

/**
 * @brief Native task and its suspended caller on a single CPU.
 */
struct cnor_x86_task
{
    /**
     * @brief Saved task context.
     */
    cnor_x86_context_t task;
    /**
     * @brief Saved scheduler caller context.
     */
    cnor_x86_context_t host;
    /**
     * @brief Portable task entry.
     */
    cnor_task_entry_fn_t entry;
    /**
     * @brief Borrowed task argument.
     */
    void *argument;
    /**
     * @brief Portable controls provided to task code.
     */
    cnor_task_control_t control;
    /**
     * @brief Last execution result.
     */
    cnor_task_result_t result;
    /**
     * @brief Whether this task is currently resumed by the caller.
     */
    bool active;
};
/**
 * @brief Alias for the native task.
 */
typedef struct cnor_x86_task cnor_x86_task_t;
#endif
