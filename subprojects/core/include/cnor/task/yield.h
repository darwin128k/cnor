/**
 * @file
 * @brief Voluntary task suspension callback.
 */
#ifndef CNOR_TASK_YIELD_H
#define CNOR_TASK_YIELD_H

#include "cnor/types/boolean.h"

/**
 * @brief Suspend the current task until its next execution interval.
 * @param[in,out] context Borrowed execution backend state.
 * @return true when the task has later been resumed, false for invalid state.
 */
typedef cnor_bool_t (*cnor_task_yield_fn_t)(void *context);

#endif /* CNOR_TASK_YIELD_H */
