/**
 * @file
 * @brief ARM926 exception-entry and IRQ masking operations.
 */
#ifndef CNOR_ARM_INTERRUPT_ENTRY_H
#define CNOR_ARM_INTERRUPT_ENTRY_H

#include "cnor/irq/mask/backend.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Install low vectors and the supplied IRQ and abort mode stacks.
 * @param[in] irq_stack_top Aligned exclusive end of the IRQ stack.
 * @param[in] abort_stack_top Aligned exclusive end of the data-abort stack.
 * Requires supervisor mode, MMU disabled and IRQ/FIQ masked.
 */
void
cnor_arm_vectors_install(cnor_uintptr_t irq_stack_top, cnor_uintptr_t abort_stack_top);

/**
 * @brief Enable normal IRQ delivery while leaving FIQ masked.
 */
void
cnor_arm_irq_enable(void);

/**
 * @brief Mask normal IRQ delivery.
 */
void
cnor_arm_irq_disable(void);

/**
 * @brief Wait for a pending or new IRQ with the scheduler state protected.
 *
 * ARM926 CP15 WFI is entered while normal IRQ delivery is masked, then
 * pending delivery is enabled before restoring the mask. May return spuriously;
 * the caller must recheck its state. Entry and return both have IRQs masked.
 */
void
cnor_arm_irq_wait(void);

/**
 * @brief Inspect normal IRQ enable state.
 * @return true when normal IRQ delivery is enabled.
 */
cnor_bool_t
cnor_arm_irq_enabled(void);

/**
 * @brief ARM mask backend for supervisor execution.
 */
extern const cnor_irq_mask_backend_t cnor_arm_irq_mask_backend;

/**
 * @brief Dispatch the active interrupt controller from the relocated native IRQ frame.
 * The continuation is on a trusted stack; normal IRQ delivery is masked.
 * @return true when a source was delivered and acknowledged.
 */
cnor_bool_t
cnor_arm_irq_dispatch(void);

/**
 * @brief Deliver and acknowledge a user-origin IRQ without a supervisor switch hook.
 * @return true for a delivered scheduling-timer IRQ; other sources are acknowledged
 * without consuming a scheduling quantum.
 */
cnor_bool_t
cnor_arm_irq_dispatch_user(void);

#endif /* CNOR_ARM_INTERRUPT_ENTRY_H */
