/**
 * @file
 * @brief Conversion of counted seconds into a date and a time of day.
 */
#ifndef CNOR_FS_CLOCK_SECONDS_H
#define CNOR_FS_CLOCK_SECONDS_H

#include "lh/core/bool.h"
#include "lh/core/datetime.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Find the date and the time of day of a 32-bit count of seconds.
 * Signed and unsigned counters are supported, which covers the years 1901 to 2106.
 * The result equals lh_timestamp_to_datetime, but no 64-bit number is divided:
 * a native target has no runtime for that.
 * @param[in] seconds Seconds since the start of 1970, negative before it.
 * @param[out] result Writable date and time, unchanged on failure.
 * @return false for a missing result or a count that fits in no 32-bit counter.
 */
lh_bool_t
cnor_fs_clock_seconds(lh_s64_t seconds, lh_datetime_t *result);

#endif /* CNOR_FS_CLOCK_SECONDS_H */
