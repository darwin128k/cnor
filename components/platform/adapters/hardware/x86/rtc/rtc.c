/**
 * @file
 * @brief Read a consistent time and translate the number formats of the clock.
 */
#include "adapters/hardware/x86/rtc/rtc.h"
#include "adapters/hardware/x86/rtc/register.h"
#include "adapters/hardware/x86/port.h"
#include "lh/core/date.h"
#include "lh/core/datetime.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/time.h"
#include "lh/core/bool.h"

/**
 * @brief Status reads before an update counts as endless; a real one takes two milliseconds.
 */
#ifndef CNOR_X86_RTC_POLLS
#    define CNOR_X86_RTC_POLLS 0x10000u
#endif /* CNOR_X86_RTC_POLLS */
/**
 * @brief Readings before the clock counts as unstable.
 */
#ifndef CNOR_X86_RTC_READINGS
#    define CNOR_X86_RTC_READINGS 8u
#endif /* CNOR_X86_RTC_READINGS */
/**
 * @brief Base of the decimal digits.
 */
#ifndef CNOR_X86_RTC_DECIMAL
#    define CNOR_X86_RTC_DECIMAL 10u
#endif /* CNOR_X86_RTC_DECIMAL */
/**
 * @brief Bits of one decimal-coded digit.
 */
#ifndef CNOR_X86_RTC_DIGIT_BITS
#    define CNOR_X86_RTC_DIGIT_BITS 4u
#endif /* CNOR_X86_RTC_DIGIT_BITS */
/**
 * @brief Mask of one decimal-coded digit.
 */
#ifndef CNOR_X86_RTC_DIGIT_MASK
#    define CNOR_X86_RTC_DIGIT_MASK 0x0fu
#endif /* CNOR_X86_RTC_DIGIT_MASK */
/**
 * @brief Hours of half a day.
 */
#ifndef CNOR_X86_RTC_HALF_DAY
#    define CNOR_X86_RTC_HALF_DAY 12u
#endif /* CNOR_X86_RTC_HALF_DAY */
/**
 * @brief Earliest accepted century, also the replacement for any other.
 */
#ifndef CNOR_X86_RTC_CENTURY_FIRST
#    define CNOR_X86_RTC_CENTURY_FIRST 20u
#endif /* CNOR_X86_RTC_CENTURY_FIRST */
/**
 * @brief Latest accepted century.
 */
#ifndef CNOR_X86_RTC_CENTURY_LAST
#    define CNOR_X86_RTC_CENTURY_LAST 21u
#endif /* CNOR_X86_RTC_CENTURY_LAST */

/**
 * @brief Registers of one reading, in the order of their use.
 */
static const lh_u8_t fields[] = {
    CNOR_X86_RTC_SECOND, CNOR_X86_RTC_MINUTE, CNOR_X86_RTC_HOUR,    CNOR_X86_RTC_DAY,
    CNOR_X86_RTC_MONTH,  CNOR_X86_RTC_YEAR,   CNOR_X86_RTC_CENTURY,
};

/**
 * @brief Read one register.
 * @param[in] index Register number.
 * @return Register value.
 */
static lh_u8_t
load(lh_u8_t index)
{
    cnor_x86_port_write8(CNOR_X86_RTC_INDEX, index);
    return cnor_x86_port_read8(CNOR_X86_RTC_DATA);
}

/**
 * @brief Read all fields outside of an update and compare them with the previous reading.
 * @param[in,out] values Previous reading, replaced by the new one.
 * @param[out] same Whether both readings agree.
 * @return false if the clock is absent or never ends its update.
 */
static lh_bool_t
sample(lh_u8_t *values, lh_bool_t *same)
{
    lh_u32_t polls = CNOR_X86_RTC_POLLS;
    while (load(CNOR_X86_RTC_STATUS_A) & CNOR_X86_RTC_UPDATING)
    {
        if (!--polls)
        {
            return lh_bool_false;
        }
    }
    *same = lh_bool_true;
    for (lh_usize_t i = 0; i < sizeof(fields); ++i)
    {
        lh_u8_t value = load(fields[i]);
        if (value != values[i])
        {
            *same = lh_bool_false;
        }
        values[i] = value;
    }
    return lh_bool_true;
}

/**
 * @brief Translate one number of the clock.
 * @param[in] value Register value.
 * @param[in] status Status register B.
 * @param[out] number Decoded number.
 * @return false for a decimal digit above nine.
 */
static lh_bool_t
decode(lh_u8_t value, lh_u8_t status, lh_u8_t *number)
{
    lh_u32_t high = (lh_u32_t)value >> CNOR_X86_RTC_DIGIT_BITS;
    lh_u32_t low = value & CNOR_X86_RTC_DIGIT_MASK;
    if (status & CNOR_X86_RTC_BINARY)
    {
        *number = value;
        return lh_bool_true;
    }
    *number = (lh_u8_t)(high * CNOR_X86_RTC_DECIMAL + low);
    return high < CNOR_X86_RTC_DECIMAL && low < CNOR_X86_RTC_DECIMAL;
}

/**
 * @brief Translate an hour of either clock face.
 * @param[in] value Register value.
 * @param[in] status Status register B.
 * @param[out] hour Hour from 0 to 23.
 * @return false for an hour that the clock face does not have.
 */
static lh_bool_t
decode_hour(lh_u8_t value, lh_u8_t status, lh_u8_t *hour)
{
    if (status & CNOR_X86_RTC_DAY_HOURS)
    {
        return decode(value, status, hour) && *hour <= LH_TIME_HOUR_MAX;
    }
    if (!decode((lh_u8_t)(value & ~CNOR_X86_RTC_AFTERNOON), status, hour) || !*hour ||
        *hour > CNOR_X86_RTC_HALF_DAY)
    {
        return lh_bool_false;
    }
    /* Twelve is the first hour of each half. */
    if (*hour == CNOR_X86_RTC_HALF_DAY)
    {
        *hour = 0;
    }
    if (value & CNOR_X86_RTC_AFTERNOON)
    {
        *hour = (lh_u8_t)(*hour + CNOR_X86_RTC_HALF_DAY);
    }
    return lh_bool_true;
}

/**
 * @brief Translate a complete reading.
 * @param[in] values Registers in the order of the field table.
 * @param[in] status Status register B.
 * @param[out] now Date and time, unspecified on failure.
 * @return true for a valid date and time.
 */
static lh_bool_t
translate(const lh_u8_t *values, lh_u8_t status, lh_datetime_t *now)
{
    lh_u8_t year;
    lh_u8_t century;
    if (!decode(*values++, status, &now->time.second) ||
        !decode(*values++, status, &now->time.minute) ||
        !decode_hour(*values++, status, &now->time.hour) ||
        !decode(*values++, status, &now->date.day) ||
        !decode(*values++, status, &now->date.month) || !decode(*values++, status, &year) ||
        year >= LH_DATE_YEAR_CENTURY)
    {
        return lh_bool_false;
    }
    if (!decode(*values, status, &century) || century < CNOR_X86_RTC_CENTURY_FIRST ||
        century > CNOR_X86_RTC_CENTURY_LAST)
    {
        century = CNOR_X86_RTC_CENTURY_FIRST;
    }
    now->date.year = (lh_u16_t)(century * LH_DATE_YEAR_CENTURY + year);
    return lh_date_ymd_is_valid(now->date.year, now->date.month, now->date.day) &&
           now->time.minute <= LH_TIME_MINUTE_MAX && now->time.second <= LH_TIME_SECOND_MAX;
}

lh_bool_t
cnor_x86_rtc_now(void *context, lh_datetime_t *now)
{
    lh_u8_t values[sizeof(fields)] = {0};
    lh_datetime_t result;
    lh_bool_t same = lh_bool_false;
    (void)context;
    if (!now || !(load(CNOR_X86_RTC_STATUS_D) & CNOR_X86_RTC_VALID))
    {
        return lh_bool_false;
    }
    for (lh_u32_t i = 0; i < CNOR_X86_RTC_READINGS && !same; ++i)
    {
        if (!sample(values, &same))
        {
            return lh_bool_false;
        }
    }
    if (!same || !translate(values, load(CNOR_X86_RTC_STATUS_B), &result))
    {
        return lh_bool_false;
    }
    *now = result;
    return lh_bool_true;
}
