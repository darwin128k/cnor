/**
 * @file
 * @brief Shared x86 descriptor-table boundary for independent interrupt adapters.
 */
#ifndef CNOR_X86_INTERRUPT_TABLE_H
#define CNOR_X86_INTERRUPT_TABLE_H

#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Install a flat GDT and the initially empty native IDT.
 *
 * Call once, with interrupts disabled, before installing native gates.
 */
void
cnor_x86_interrupt_prepare(void);

/**
 * @brief Install a supervisor interrupt gate for a native assembly entry.
 * @param[in] vector Native vector number in the range from zero to 255.
 * @param[in] entry Non-null assembly entry, not an ordinary C handler.
 * @return true on success, false for invalid input.
 *
 * The caller masks deliveries while changing the table.
 */
cnor_bool_t
cnor_x86_interrupt_gate(cnor_uint32_t vector, void (*entry)(void));
/**
 * @brief Install a user-callable interrupt gate in the native IDT.
 * @param[in] vector Native vector number in the range from zero to 255.
 * @param[in] entry Non-null native user-call assembly entry.
 * @return true on success, false for invalid input.
 *
 * The caller masks deliveries while changing the table.
 */
cnor_bool_t
cnor_x86_interrupt_user_gate(cnor_uint32_t vector, void (*entry)(void));

#endif /* CNOR_X86_INTERRUPT_TABLE_H */
