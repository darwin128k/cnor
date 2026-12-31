/**
 * @file
 * @brief DB2010 TIMER1 upcounter registers and model input clock.
 */
#ifndef CNOR_DB2010_TIMER_REGISTER_H
#define CNOR_DB2010_TIMER_REGISTER_H

/**
 * @brief Timer controller control register.
 */
#ifndef CNOR_DB2010_TIMER_CONTROL
#    define CNOR_DB2010_TIMER_CONTROL 0xf9010000u

#endif /* CNOR_DB2010_TIMER_CONTROL */

/**
 * @brief TIMER1 terminal count (period minus one).
 */
#ifndef CNOR_DB2010_TIMER_LOAD
#    define CNOR_DB2010_TIMER_LOAD 0xf9010004u

#endif /* CNOR_DB2010_TIMER_LOAD */

/**
 * @brief Enable TIMER1 without TIMER2.
 */
#ifndef CNOR_DB2010_TIMER_ENABLE
#    define CNOR_DB2010_TIMER_ENABLE 1u

#endif /* CNOR_DB2010_TIMER_ENABLE */

/**
 * @brief TIMER1 source frequency from W810i model profile.
 */
#ifndef CNOR_DB2010_TIMER_INPUT_HZ
#    define CNOR_DB2010_TIMER_INPUT_HZ 32768u

#endif /* CNOR_DB2010_TIMER_INPUT_HZ */

#endif /* CNOR_DB2010_TIMER_REGISTER_H */
