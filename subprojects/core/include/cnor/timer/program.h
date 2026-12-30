/**
 * @file
 * @brief Periodic timer programming callback.
 */
#ifndef CNOR_TIMER_PROGRAM_H
#define CNOR_TIMER_PROGRAM_H

#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Program periodic hardware events at a requested frequency.
 * @param[in,out] context Borrowed hardware state.
 * @param[in] frequency_hz Nonzero requested frequency in hertz.
 * @return true if the configuration is supported and active, false otherwise.
 *
 * The backend may quantize the frequency to its hardware resolution.
 * On failure it must leave the source inactive.
 */
typedef cnor_bool_t (*cnor_timer_program_fn_t)(void *context, cnor_uint32_t frequency_hz);

#endif /* CNOR_TIMER_PROGRAM_H */
