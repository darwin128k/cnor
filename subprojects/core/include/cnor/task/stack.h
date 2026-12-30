/**
 * @file
 * @brief Shared stackful execution lifecycle, independent of CPU register layout.
 */
#ifndef CNOR_TASK_STACK_H
#define CNOR_TASK_STACK_H

#include "cnor/task/stack/state.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize a task on caller-owned stack and native context storage.
 * @param[out] task Stable writable execution state.
 * @param[in] backend Borrowed native stack operations.
 * @param[out] task_context Writable native context for the task.
 * @param[out] host_context Distinct writable native caller context.
 * @param[in,out] stack Low address of writable stack storage.
 * @param[in] size Stack size in bytes.
 * @param[in] entry Required portable task entry.
 * @param[in,out] argument Borrowed task argument.
 * @return true after successful preparation, false otherwise.
 *
 * All storage is caller-owned, disjoint, and live until the task terminates.
 * Native storage size, alignment and CPU constraints belong to the backend.
 */
cnor_bool_t
cnor_stack_task_init(cnor_stack_task_t *task, const cnor_stack_backend_t *backend,
                     void *task_context, void *host_context, void *stack, cnor_size_t size,
                     cnor_task_entry_fn_t entry, void *argument);

/**
 * @brief Resume a prepared task until it suspends or ends.
 * @param[in,out] context Initialized stackful task state.
 * @return Task execution outcome, or ERROR for a terminal or active context.
 *
 * A blocked context may resume only when its scheduler authorizes delivery.
 */
cnor_task_result_t
cnor_stack_task_resume(void *context);

/**
 * @brief Suspend an executing task with an explicit resumable outcome.
 * @param[in,out] task Initialized current task.
 * @param[in] result YIELDED or BLOCKED.
 * @return true on later resumption, false on invalid state.
 */
cnor_bool_t
cnor_stack_task_suspend(cnor_stack_task_t *task, cnor_task_result_t result);

#endif /* CNOR_TASK_STACK_H */
