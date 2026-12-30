/**
 * @file
 * @brief Entry signature for a stackful cooperative task.
 */
#ifndef CNOR_TASK_ENTRY_H
#define CNOR_TASK_ENTRY_H

#include "cnor/task/control.h"
#include "cnor/types/boolean.h"

/**
 * @brief Execute task code, optionally yielding through its borrowed controls.
 * @param[in,out] context Borrowed task argument.
 * @param[in] control Live suspension controls, valid throughout task execution.
 * @return true for successful completion, false for task failure.
 */
typedef cnor_bool_t (*cnor_task_entry_fn_t)(void *context, const cnor_task_control_t *control);

#endif /* CNOR_TASK_ENTRY_H */
