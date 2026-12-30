/**
 * @file
 * @brief Replaceable native stack execution operations.
 */
#ifndef CNOR_TASK_STACK_BACKEND_H
#define CNOR_TASK_STACK_BACKEND_H

#include "cnor/task/stack/prepare.h"
#include "cnor/task/stack/switch.h"

/**
 * @brief Minimal architecture-specific stack mechanics.
 */
struct cnor_stack_backend
{
    /**
     * @brief Required native initial-context preparation.
     */
    cnor_stack_prepare_fn_t prepare;
    /**
     * @brief Required native context switch.
     */
    cnor_stack_switch_fn_t switch_context;
};
/**
 * @brief Alias for native stack backend.
 */
typedef struct cnor_stack_backend cnor_stack_backend_t;

#endif /* CNOR_TASK_STACK_BACKEND_H */
