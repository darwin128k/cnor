/**
 * @file
 * @brief Battery-backed real-time clock of the PC.
 */
#ifndef CNOR_X86_RTC_H
#define CNOR_X86_RTC_H

#include "lh/core/bool.h"
#include "lh/core/datetime.h"

/**
 * @brief Read the clock; suitable as the callback of cnor_fs_clock_t.
 * The caller serializes access to both ports. The clock is only read, polled for a
 * bounded number of accesses and accepted once two readings agree. A century that is
 * neither 20 nor 21 is taken as 20, because not every firmware maintains it.
 * @param[in] context Unused, may be NULL.
 * @param[out] now Valid date and time as the clock shows it; unchanged on failure.
 * @return false for an absent clock, a lost time or an invalid one.
 */
lh_bool_t
cnor_x86_rtc_now(void *context, lh_datetime_t *now);

#endif /* CNOR_X86_RTC_H */
