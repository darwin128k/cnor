/**
 * @file
 * @brief Compare the conversion of 32-bit counters with the 64-bit timestamps of LH.
 */
#include "cnor/fs/clock/seconds.h"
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
 * @brief Convert one count in both ways.
 * @param[in] seconds Seconds since 1970.
 * @return true if the results agree.
 */
static bool
agrees(int64_t seconds)
{
    lh_datetime_t actual, expected;
    lh_timestamp_to_datetime(seconds, &expected);
    return cnor_fs_clock_seconds(seconds, &actual) && lh_datetime_equals(&actual, &expected);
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
    lh_datetime_t result = {{1, 2, 3}, {4, 5, 6}};
    CHECK(argc == 2);
    if (!strcmp(argv[1], "days"))
    {
        /* The first and the last second of every day that a counter can express. */
        for (int64_t day = INT32_MIN / 86400; day <= UINT32_MAX / 86400; ++day)
        {
            CHECK(agrees(day * 86400) && agrees(day * 86400 - 1));
        }
        CHECK(agrees(INT32_MIN) && agrees(INT32_MAX) && agrees(UINT32_MAX));
    }
    else
    {
        CHECK(!strcmp(argv[1], "range"));
        CHECK(!cnor_fs_clock_seconds(0, NULL));
        CHECK(!cnor_fs_clock_seconds((int64_t)INT32_MIN - 1, &result));
        CHECK(!cnor_fs_clock_seconds((int64_t)UINT32_MAX + 1, &result));
        CHECK(result.date.year == 1u && result.date.day == 3u && result.time.second == 6u);
    }
    return 0;
}
