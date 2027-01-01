/**
 * @file
 * @brief Count years and months instead of dividing 64-bit numbers.
 */
#include "cnor/fs/clock/seconds.h"
#include "lh/core/date.h"
#include "lh/core/datetime.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/time.h"
#include "lh/core/bool.h"

/**
 * @brief Seconds of one day.
 */
#ifndef CNOR_FS_CLOCK_DAY_SECONDS
#    define CNOR_FS_CLOCK_DAY_SECONDS 86400u
#endif /* CNOR_FS_CLOCK_DAY_SECONDS */
/**
 * @brief Year in which the count starts.
 */
#ifndef CNOR_FS_CLOCK_YEAR_FIRST
#    define CNOR_FS_CLOCK_YEAR_FIRST 1970u
#endif /* CNOR_FS_CLOCK_YEAR_FIRST */

lh_bool_t
cnor_fs_clock_seconds(lh_s64_t seconds, lh_datetime_t *result)
{
    if (!result || seconds < LH_S32_T_MIN || seconds > (lh_s64_t)LH_U32_T_MAX)
    {
        return lh_bool_false;
    }
    lh_date_t date;
    date.year = CNOR_FS_CLOCK_YEAR_FIRST;
    date.month = LH_DATE_MONTH_MIN;
    lh_u32_t days, rest;
    if (seconds >= 0)
    {
        days = (lh_u32_t)seconds / CNOR_FS_CLOCK_DAY_SECONDS;
        rest = (lh_u32_t)seconds % CNOR_FS_CLOCK_DAY_SECONDS;
    }
    else
    {
        /* Go back by whole years, then count the days forward from there. */
        lh_u32_t before = (lh_u32_t)(-1 - seconds);
        lh_u32_t missing = before / CNOR_FS_CLOCK_DAY_SECONDS + 1u;
        rest = CNOR_FS_CLOCK_DAY_SECONDS - 1u - before % CNOR_FS_CLOCK_DAY_SECONDS;
        days = 0;
        while (days < missing)
        {
            days += lh_date_year_days(--date.year);
        }
        days -= missing;
    }
    while (days >= lh_date_year_days(date.year))
    {
        days -= lh_date_year_days(date.year++);
    }
    while (days >= lh_date_days_in_month(date.year, date.month))
    {
        days -= lh_date_days_in_month(date.year, date.month++);
    }
    date.day = (lh_date_day_t)(days + LH_DATE_DAY_MIN);
    result->date = date;
    lh_time_from_seconds_of_day(rest, &result->time);
    return lh_bool_true;
}
