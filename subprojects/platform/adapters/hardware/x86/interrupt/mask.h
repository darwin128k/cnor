/**
 * @file
 * @brief Native interrupt flag control for supervisor execution boundaries.
 */
#ifndef CNOR_X86_INTERRUPT_MASK_H
#define CNOR_X86_INTERRUPT_MASK_H

#include "cnor/irq/mask/backend.h"
#include "cnor/types/boolean.h"

/**
 * @brief Enable maskable interrupts on the current CPU.
 */
void
cnor_x86_interrupt_enable(void);

/**
 * @brief Disable maskable interrupts on the current CPU.
 */
void
cnor_x86_interrupt_disable(void);

/**
 * @brief Inspect the current CPU interrupt-enable flag.
 * @return true when maskable interrupts are enabled.
 */
cnor_bool_t
cnor_x86_interrupt_enabled(void);
/**
 * @brief x86 mask backend for supervisor execution.
 */
extern const cnor_irq_mask_backend_t cnor_x86_irq_mask_backend;
/**
 * @brief Wait for one interrupt and return with interrupts disabled.
 *
 * The STI/HLT sequence avoids a lost wake between enabling and sleeping.
 */
void
cnor_x86_irq_wait(void);

#endif /* CNOR_X86_INTERRUPT_MASK_H */
