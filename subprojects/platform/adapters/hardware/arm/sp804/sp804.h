/**
 * @file
 * @brief SP804 periodic timer backend.
 */
#ifndef CNOR_ARM_SP804_H
#define CNOR_ARM_SP804_H

#include "cnor/types/numeric.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief One SP804 channel and its board-supplied input clock.
 */
struct cnor_sp804
{
    /**
     * @brief Native register base of channel zero.
     */
    cnor_uintptr_t base;
    /**
     * @brief Timer input frequency in hertz.
     */
    cnor_uint32_t input_hz;
};
/**
 * @brief Alias for SP804 state.
 */
typedef struct cnor_sp804 cnor_sp804_t;

/**
 * @brief Program periodic interrupt delivery.
 * @param[in,out] context Borrowed SP804 state.
 * @param[in] frequency_hz Requested frequency in hertz.
 * @return true for a representable period, false otherwise.
 */
cnor_bool_t
cnor_sp804_program(void *context, cnor_uint32_t frequency_hz);

/**
 * @brief Stop the timer and clear pending device interrupt state.
 * @param[in,out] context Borrowed SP804 state.
 */
void
cnor_sp804_stop(void *context);

/**
 * @brief Clear a pending device interrupt.
 * @param[in,out] timer Borrowed timer state.
 * @return true if the channel reported a pending masked interrupt.
 */
cnor_bool_t
cnor_sp804_acknowledge(cnor_sp804_t *timer);

#endif /* CNOR_ARM_SP804_H */
