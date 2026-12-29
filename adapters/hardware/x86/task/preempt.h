/**
 * @file
 * @brief Timer-driven suspension at the acknowledged native interrupt boundary.
 */
#ifndef CNOR_X86_PREEMPT_H
#define CNOR_X86_PREEMPT_H
#include "adapters/hardware/x86/task/preempt/task.h"

/**
 * @brief Configure one inactive preemption session.
 * @param[out] session Writable session, live until all its tasks terminate.
 * @param[in] ticks Number of actual IRQ deliveries per slice.
 * @return true on valid input, false otherwise.
 */
bool
cnor_x86_preempt_init(cnor_x86_preempt_session_t *session, uint32_t ticks);

/**
 * @brief Prepare a new preemptible stackful task.
 * @param[out] task Native task state, kept at a stable address.
 * @param[in,out] session Initialized borrowed preemption session.
 * @param[in,out] stack Writable low address of independent stack storage.
 * @param[in] size Stack size in bytes.
 * @param[in] entry Required portable task entry.
 * @param[in,out] argument Borrowed task argument.
 * @return true when initialized, false otherwise.
 *
 * Task code must not manipulate interrupt flags or use unsynchronized shared
 * state. The caller must provide enough stack space for nested IRQ frames.
 */
bool
cnor_x86_preempt_task_init(cnor_x86_preempt_task_t *task, cnor_x86_preempt_session_t *session,
                           void *stack, size_t size, cnor_task_entry_fn_t entry, void *argument);

/**
 * @brief Bind optional event controls before the task is first registered or resumed.
 * @param[in,out] task Initialized inactive task.
 * @param[in,out] scheduler Borrowed scheduler that will own this task's registration.
 * @return true on successful binding, false for invalid or already bound state.
 */
bool
cnor_x86_preempt_bind_wait(cnor_x86_preempt_task_t *task, cnor_scheduler_t *scheduler);

/**
 * @brief Resume a preemptible task from the masked scheduler context.
 * @param[in,out] context Initialized native preemptible task.
 * @return Yielded (including timer preemption), finished, or error.
 *
 * Returns with maskable interrupts disabled.
 */
cnor_task_result_t
cnor_x86_preempt_resume(void *context);

/**
 * @brief Account for one completed timer IRQ and suspend the active task on expiration.
 * @param[in,out] context Borrowed preemption session.
 *
 * Invoke only after controller acknowledgment, with the native IRQ frame
 * still on the task stack and maskable interrupts disabled.
 */
void
cnor_x86_preempt_tick(void *context);
#endif
