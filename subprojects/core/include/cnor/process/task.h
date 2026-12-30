/**
 * @file
 * @brief Optional composition of user continuations and generic task intervals.
 */
#ifndef CNOR_PROCESS_TASK_H
#define CNOR_PROCESS_TASK_H

#include "cnor/process/task/state.h"
#include "cnor/task/result.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize a caller-owned process task before registration.
 * @param[out] task Inactive storage.
 * @param[in,out] cpu Initialized single-CPU selector.
 * @param[in] image Borrowed immutable image and exclusive native continuation.
 * @param[in,out] calls Initialized borrowed syscall dispatcher.
 * @param[in] enter Native entry operation.
 * @return true on valid input.
 *
 * The borrowed objects must remain live until the task terminates.
 * Register this task only once, and do not reinitialize a registered task.
 */
cnor_bool_t
cnor_process_task_init(cnor_process_task_t *task, cnor_space_t *cpu,
                       const cnor_process_image_t *image, cnor_syscall_t *calls,
                       cnor_process_enter_fn_t enter);

/**
 * @brief Execute one interval through the existing generic scheduler.
 * @param[in,out] context Initialized process task.
 * @return Yielded, blocked, finished after exit or fault, or error.
 *
 * Requires serialized scheduler execution and masked IRQs. A blocked syscall
 * must already have registered its event wait with the owning scheduler.
 */
cnor_task_result_t
cnor_process_task_resume(void *context);

#endif /* CNOR_PROCESS_TASK_H */
