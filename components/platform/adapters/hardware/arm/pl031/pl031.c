/**
 * @file
 * @brief Turn the seconds of a PL031 into a date and a time of day.
 */
#include "adapters/hardware/arm/pl031/pl031.h"
#include "adapters/hardware/arm/pl031/register.h"
#include "adapters/hardware/mmio.h"
#include "lh/core/date.h"
#include "lh/core/datetime.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/time.h"
#include "lh/core/bool.h"

/**
 * @brief Seconds of one day.
 */
#ifndef CNOR_PL031_DAY_SECONDS
#    define CNOR_PL031_DAY_SECONDS 86400u
#endif /* CNOR_PL031_DAY_SECONDS */
/**
 * @brief Year in which the counter starts.
 */
#ifndef CNOR_PL031_YEAR_FIRST
#    define CNOR_PL031_YEAR_FIRST 1970u
#endif /* CNOR_PL031_YEAR_FIRST */

/**
 * @brief Find the date of a day.
 * The timestamps of LH divide 64-bit numbers, for which a native target has no runtime.
 * At most 136 years are counted here.
 * @param[in] days Days since 1 January 1970, limited by the 32-bit counter.
 * @param[out] date Writable date.
 */
static void
find_date(lh_u32_t days, lh_date_t *date)
{
    date->year = CNOR_PL031_YEAR_FIRST;
    date->month = LH_DATE_MONTH_MIN;
    while (days >= lh_date_year_days(date->year))
    {
        days -= lh_date_year_days(date->year++);
    }
    while (days >= lh_date_days_in_month(date->year, date->month))
    {
        days -= lh_date_days_in_month(date->year, date->month++);
    }
    date->day = (lh_u8_t)(days + LH_DATE_DAY_MIN);
}

lh_bool_t
cnor_pl031_now(void *context, lh_datetime_t *now)
{
    const cnor_pl031_t *clock = context;
    if (!clock || !clock->base || !now ||
        !(cnor_mmio_read32(clock->base + CNOR_PL031_CONTROL) & CNOR_PL031_RUNNING))
    {
        return lh_bool_false;
    }
    lh_u32_t seconds = cnor_mmio_read32(clock->base + CNOR_PL031_DATA);
    lh_time_from_seconds_of_day(seconds % CNOR_PL031_DAY_SECONDS, &now->time);
    find_date(seconds / CNOR_PL031_DAY_SECONDS, &now->date);
    return lh_bool_true;
}
