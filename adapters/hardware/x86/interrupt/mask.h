/**
 * @file
 * @brief Native interrupt flag control for supervisor execution boundaries.
 */
#ifndef CNOR_X86_INTERRUPT_MASK_H
#define CNOR_X86_INTERRUPT_MASK_H
#include <stdbool.h>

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
bool
cnor_x86_interrupt_enabled(void);
#endif
