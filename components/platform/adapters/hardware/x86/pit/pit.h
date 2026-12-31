/**
 * @file
 * @brief PC programmable interval timer backend.
 */
#ifndef CNOR_X86_PIT_H
#define CNOR_X86_PIT_H

#include "cnor/timer/backend.h"
#include "lh/numeric/fixed/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Program PIT channel zero and unmask IRQ0.
 * @param[in,out] context Unused hardware context.
 * @param[in] frequency_hz Desired frequency, quantized to a valid PIT divisor.
 * @return true on successful programming, false for unsupported frequency.
 *
 * The caller must keep CPU interrupts disabled while configuring.
 */
lh_bool_t
cnor_x86_pit_program(void *context, lh_uint32_t frequency_hz);

/**
 * @brief Stop PIT interrupt delivery by masking IRQ0.
 * @param[in,out] context Unused hardware context.
 */
void
cnor_x86_pit_stop(void *context);

#endif /* CNOR_X86_PIT_H */
