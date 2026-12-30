/**
 * @file
 * @brief Shared time-sliced execution through native stack and IRQ-mask contracts.
 */
#ifndef CNOR_TASK_PREEMPT_H
#define CNOR_TASK_PREEMPT_H

#include "cnor/task/preempt/state.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Configure one inactive preemption session.
 * @param[out] session Writable session, live until its tasks terminate.
 * @param[in] mask Borrowed native IRQ mask operations.
 * @param[in] ticks Number of actual IRQ deliveries per slice.
 * @return true on valid input, false otherwise.
 */
cnor_bool_t
cnor_preempt_init(cnor_preempt_session_t *session, const cnor_irq_mask_backend_t *mask,
                  cnor_uint32_t ticks);

/**
 * @brief Prepare a new preemptible stackful task.
 * @param[out] task Stable writable task state.
 * @param[in,out] session Borrowed initialized session.
 * @param[in] backend Borrowed native stack operations.
 * @param[out] task_context Writable native task context.
 * @param[out] host_context Distinct writable native caller context.
 * @param[in,out] stack Writable low address of independent stack storage.
 * @param[in] size Stack size in bytes.
 * @param[in] entry Required portable task entry.
 * @param[in,out] argument Borrowed task argument.
 * @return true when initialized, false otherwise.
 *
 * Task code must not manipulate IRQ flags or use unsynchronized shared state.
 * Supply enough stack space for full native interrupt frames.
 */
cnor_bool_t
cnor_preempt_task_init(cnor_preempt_task_t *task, cnor_preempt_session_t *session,
                       const cnor_stack_backend_t *backend, void *task_context, void *host_context,
                       void *stack, cnor_size_t size, cnor_task_entry_fn_t entry, void *argument);

/**
 * @brief Enable optional event controls before the task is first resumed.
 * @param[in,out] task Initialized inactive task.
 * @param[in,out] scheduler Borrowed scheduler owning this task's registration.
 * @return true when bound, false otherwise.
 */
cnor_bool_t
cnor_preempt_bind_wait(cnor_preempt_task_t *task, cnor_scheduler_t *scheduler);

/**
 * @brief Resume from the masked scheduler context.
 * @param[in,out] context Initialized preemptible task.
 * @return Yielded (including preemption), blocked, finished or error.
 *
 * Returns with normal interrupt delivery masked.
 */
cnor_task_result_t
cnor_preempt_resume(void *context);

/**
 * @brief Count one completed timer IRQ and suspend the active task on expiration.
 * @param[in,out] context Borrowed preemption session.
 *
 * Invoke only after controller acknowledgment, with the full native IRQ
 * continuation on the task stack and normal interrupt delivery masked.
 */
void
cnor_preempt_tick(void *context);

#endif /* CNOR_TASK_PREEMPT_H */
