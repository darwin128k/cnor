/**
 * @file
 * @brief x86 stackful task storage.
 */
#ifndef CNOR_X86_TASK_STATE_H
#define CNOR_X86_TASK_STATE_H
#include "adapters/hardware/x86/task/context.h"
#include "cnor/task/stack/state.h"

/**
 * @brief Native context storage and the shared execution mechanism.
 */
struct cnor_x86_task
{
    /**
     * @brief Saved task context.
     */
    cnor_x86_context_t task;
    /**
     * @brief Saved caller context.
     */
    cnor_x86_context_t host;
    /**
     * @brief Portable execution state.
     */
    cnor_stack_task_t execution;
};
/**
 * @brief Alias for native task state.
 */
typedef struct cnor_x86_task cnor_x86_task_t;
#endif
