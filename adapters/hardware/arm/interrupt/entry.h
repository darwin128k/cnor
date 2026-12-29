/**
 * @file
 * @brief ARM926 exception-entry and IRQ masking operations.
 */
#ifndef CNOR_ARM_INTERRUPT_ENTRY_H
#define CNOR_ARM_INTERRUPT_ENTRY_H
#include <stdint.h>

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
 * @brief Dispatch the active interrupt controller from the native IRQ frame.
 */
void
cnor_arm_irq_dispatch(void);
#endif
