/**
 * @file
 * @brief Verify the PL031 real-time clock on simulated registers.
 */
#include "adapters/hardware/arm/pl031/pl031.h"
#include "adapters/hardware/mmio.h"
#include "lh/core/timestamp.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Base of the simulated registers.
 */
#ifndef BASE
#    define BASE 0x1000u
#endif /* BASE */

/**
 * @brief Value of the seconds counter.
 */
static lh_u32_t seconds;
/**
 * @brief Value of the control register.
 */
static lh_u32_t control = 1u;
/**
 * @brief Accesses that the driver must not make.
 */
static unsigned violations;

lh_u32_t
cnor_mmio_read32(lh_uaddr_t address)
{
    if (address == BASE)
    {
        return seconds;
    }
    if (address != BASE + 0x0cu)
    {
        ++violations;
    }
    return control;
}

void
cnor_mmio_write32(lh_uaddr_t address, lh_u32_t value)
{
    (void)address;
    (void)value;
    ++violations;
}

/**
 * @brief Read the clock and compare the result with the 64-bit timestamps of LH.
 * @param[in] value Seconds since 1970.
 * @return true if both conversions agree.
 */
static bool
agrees(lh_u32_t value)
{
    cnor_pl031_t clock = {BASE};
    lh_datetime_t now, expected;
    seconds = value;
    lh_timestamp_to_datetime(value, &expected);
    return cnor_pl031_now(&clock, &now) && lh_datetime_equals(&now, &expected);
}

/**
 * @brief Exercise one case.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_pl031_t clock = {BASE};
    lh_datetime_t now = {{1, 2, 3}, {4, 5, 6}};
    if (!strcmp(selected, "date"))
    {
        seconds = 1772600768u;
        lh_test_require(test, cnor_pl031_now(&clock, &now));
        lh_test_require(test, now.date.year == 2026u && now.date.month == 3u && now.date.day == 4u);
        lh_test_require(test,
                        now.time.hour == 5u && now.time.minute == 6u && now.time.second == 8u);
        /* The first and the last second of every day that the counter can express. */
        for (lh_u32_t day = 0; day <= UINT32_MAX / 86400u; ++day)
        {
            lh_test_require(test, agrees(day * 86400u) && (!day || agrees(day * 86400u - 1u)));
        }
        lh_test_require(test, agrees(UINT32_MAX));
    }
    else
    {
        lh_test_require(test, !strcmp(selected, "failure"));
        lh_test_require(test, !cnor_pl031_now(NULL, &now) && !cnor_pl031_now(&clock, NULL));
        control = 0;
        lh_test_require(test, !cnor_pl031_now(&clock, &now) && now.date.year == 1u &&
                                  now.time.second == 6u);
        control = 1u;
        clock.base = 0;
        lh_test_require(test, !cnor_pl031_now(&clock, &now));
    }
    lh_test_require(test, !violations);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("pl031", "date", run_case),
    lh_test_entry_initializer("pl031", "failure", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
