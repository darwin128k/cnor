/**
 * @file
 * @brief Verify the PL031 real-time clock on simulated registers.
 */
#include "adapters/hardware/arm/pl031/pl031.h"
#include "adapters/hardware/mmio.h"
#include "lh/core/timestamp.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Report a failed assertion.
 * @param[in] condition Test assertion.
 */
#ifndef CHECK
#    define CHECK(condition)                                                                       \
        do                                                                                         \
        {                                                                                          \
            if (!(condition))                                                                      \
            {                                                                                      \
                fprintf(stderr, "line %d: %s\n", __LINE__, #condition);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */
/**
 * @brief Base of the simulated registers.
 */
#ifndef BASE
#    define BASE 0x1000u
#endif /* BASE */

/**
 * @brief Value of the seconds counter.
 */
static uint32_t seconds;
/**
 * @brief Value of the control register.
 */
static uint32_t control = 1u;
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
agrees(uint32_t value)
{
    cnor_pl031_t clock = {BASE};
    lh_datetime_t now, expected;
    seconds = value;
    lh_timestamp_to_datetime(value, &expected);
    return cnor_pl031_now(&clock, &now) && lh_datetime_equals(&now, &expected);
}

/**
 * @brief Exercise one case.
 * @param[in] argc Argument count.
 * @param[in] argv Case name.
 * @return Zero for success.
 */
int
main(int argc, char **argv)
{
    cnor_pl031_t clock = {BASE};
    lh_datetime_t now = {{1, 2, 3}, {4, 5, 6}};
    CHECK(argc == 2);
    if (!strcmp(argv[1], "date"))
    {
        seconds = 1772600768u;
        CHECK(cnor_pl031_now(&clock, &now));
        CHECK(now.date.year == 2026u && now.date.month == 3u && now.date.day == 4u);
        CHECK(now.time.hour == 5u && now.time.minute == 6u && now.time.second == 8u);
        /* The first and the last second of every day that the counter can express. */
        for (uint32_t day = 0; day <= UINT32_MAX / 86400u; ++day)
        {
            CHECK(agrees(day * 86400u) && (!day || agrees(day * 86400u - 1u)));
        }
        CHECK(agrees(UINT32_MAX));
    }
    else
    {
        CHECK(!strcmp(argv[1], "failure"));
        CHECK(!cnor_pl031_now(NULL, &now) && !cnor_pl031_now(&clock, NULL));
        control = 0;
        CHECK(!cnor_pl031_now(&clock, &now) && now.date.year == 1u && now.time.second == 6u);
        control = 1u;
        clock.base = 0;
        CHECK(!cnor_pl031_now(&clock, &now));
    }
    CHECK(!violations);
    return 0;
}
