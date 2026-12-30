/**
 * @file
 * @brief Compose user process intervals with the shared logical quantum.
 */
#ifndef CNOR_PROCESS_PREEMPT_H
#define CNOR_PROCESS_PREEMPT_H

#include "cnor/process/preempt/state.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Prepare a preemptible process task before registration.
 * @param[out] task Inactive storage, live until completion.
 * @param[in,out] cpu Initialized serialized address-space selector.
 * @param[in] image Prepared image, with exclusive native continuation and no existing IRQ policy.
 * @param[in,out] calls Borrowed initialized syscall dispatcher.
 * @param[in] enter Native entry supporting user-mode timer interrupts.
 * @param[in] ticks Nonzero delivered timer interrupts per interval.
 * @return true on valid input.
 *
 * The image descriptor is copied; mappings, native storage and syscall context
 * remain borrowed. The caller must install the timer IRQ before scheduling.
 * The native user IRQ path must not invoke a supervisor stack-switch hook.
 */
cnor_bool_t
cnor_process_preempt_init(cnor_process_preempt_t *task, cnor_space_t *cpu,
                          const cnor_process_image_t *image, cnor_syscall_t *calls,
                          cnor_process_enter_fn_t enter, cnor_uint32_t ticks);

/**
 * @brief Resume one process interval with a fresh timer budget.
 * @param[in,out] context Initialized preemptible process task.
 * @return Generic task disposition; IRQs remain masked in the scheduler.
 */
cnor_task_result_t
cnor_process_preempt_resume(void *context);

#endif /* CNOR_PROCESS_PREEMPT_H */
