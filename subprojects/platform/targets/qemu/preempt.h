/**
 * @file
 * @brief Shared QEMU non-yielding task probe.
 */
#ifndef CNOR_QEMU_PREEMPT_PROBE_H
#define CNOR_QEMU_PREEMPT_PROBE_H

#include "cnor/memory/physical.h"
#include "cnor/task/preempt.h"
#include "cnor/irq/post.h"
#include "cnor/types/boolean.h"

/**
 * @brief Number of real timer notifications per preemptive execution interval.
 */
#ifndef CNOR_QEMU_PREEMPT_TICKS
#    define CNOR_QEMU_PREEMPT_TICKS 2u

#endif /* CNOR_QEMU_PREEMPT_TICKS */

/**
 * @brief Number of peer-dependent rendezvous rounds.
 */
#ifndef CNOR_QEMU_PREEMPT_ROUNDS
#    define CNOR_QEMU_PREEMPT_ROUNDS 3u

#endif /* CNOR_QEMU_PREEMPT_ROUNDS */

/**
 * @brief Maximum scheduling decisions before the smoke test fails.
 */
#ifndef CNOR_QEMU_PREEMPT_MAX_STEPS
#    define CNOR_QEMU_PREEMPT_MAX_STEPS 128u

#endif /* CNOR_QEMU_PREEMPT_MAX_STEPS */

/**
 * @brief Attach an acknowledged IRQ hook for the current board.
 * @param[in] hook Required callback.
 * @param[in,out] context Borrowed hook state.
 * @return true on successful attachment.
 */
typedef cnor_bool_t (*cnor_qemu_hook_attach_fn_t)(cnor_irq_post_fn_t hook, void *context);

/**
 * @brief Detach the acknowledged IRQ hook for the current board.
 */
typedef void (*cnor_qemu_hook_detach_fn_t)(void);

/**
 * @brief Run identical non-yielding tasks using selected native backends.
 * @param[in,out] physical Initialized allocator of identity-accessible stack pages.
 * @param[in] backend Borrowed native stack operations.
 * @param[in] mask Borrowed native IRQ mask operations.
 * @param[in,out] task_contexts Array of native task context pointers.
 * @param[in,out] host_contexts Array of native host context pointers.
 * @param[in] attach Required acknowledged timer IRQ hook attachment.
 * @param[in] detach Required IRQ hook detachment.
 * @return true if real IRQs preempt both tasks and they complete their rendezvous.
 */
cnor_bool_t
cnor_qemu_preempt_probe(cnor_physical_t *physical, const cnor_stack_backend_t *backend,
                        const cnor_irq_mask_backend_t *mask, void *const *task_contexts,
                        void *const *host_contexts, cnor_qemu_hook_attach_fn_t attach,
                        cnor_qemu_hook_detach_fn_t detach);

#endif /* CNOR_QEMU_PREEMPT_PROBE_H */
