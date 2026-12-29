/**
 * @file
 * @brief ARM926 exception-entry and IRQ masking operations.
 */
#ifndef CNOR_ARM_INTERRUPT_ENTRY_H
#define CNOR_ARM_INTERRUPT_ENTRY_H
#include <stdint.h>
#include "cnor/irq/mask/backend.h"

/**
 * @brief Install low vectors and the supplied IRQ mode stack.
 * @param[in] irq_stack_top Aligned exclusive end of the IRQ stack.
 * Requires supervisor mode, MMU disabled and IRQ/FIQ masked.
 */
void
cnor_arm_vectors_install(uintptr_t irq_stack_top);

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
 * @brief Inspect normal IRQ enable state.
 * @return true when normal IRQ delivery is enabled.
 */
bool
cnor_arm_irq_enabled(void);

/**
 * @brief ARM mask backend for supervisor execution.
 */
extern const cnor_irq_mask_backend_t cnor_arm_irq_mask_backend;

/**
 * @brief Dispatch the active interrupt controller from the relocated native IRQ frame.
 * The continuation is on the interrupted supervisor stack; normal IRQ delivery is masked.
 */
void
cnor_arm_irq_dispatch(void);
#endif
