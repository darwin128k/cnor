/**
 * @file
 * @brief DB2010 periodic timer backend.
 */
#ifndef CNOR_DB2010_TIMER_H
#define CNOR_DB2010_TIMER_H

#include "cnor/timer/backend.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Program periodic TIMER1 using an exact divisor of model clock.
 * @param[in,out] context Unused fixed-address backend context.
 * @param[in] frequency_hz Requested frequency in hertz.
 * @return true for nonzero exact divisors only.
 */
cnor_bool_t
cnor_db2010_timer_program(void *context, cnor_uint32_t frequency_hz);

/**
 * @brief Stop TIMER1 with IRQ delivery already masked.
 * @param[in,out] context Unused fixed-address backend context.
 */
void
cnor_db2010_timer_stop(void *context);

#endif /* CNOR_DB2010_TIMER_H */
