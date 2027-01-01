/**
 * @file
 * @brief Compare the conversion of 32-bit counters with the 64-bit timestamps of LH.
 */
#include "cnor/fs/clock/seconds.h"
#include "lh/core/timestamp.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    lh_datetime_t result = {{1, 2, 3}, {4, 5, 6}};
    if (!strcmp(selected, "days"))
    {
        /* The first and the last second of every day that a counter can express. */
        for (int64_t day = INT32_MIN / 86400; day <= UINT32_MAX / 86400; ++day)
        {
            lh_test_require(test, agrees(day * 86400) && agrees(day * 86400 - 1));
        }
        lh_test_require(test, agrees(INT32_MIN) && agrees(INT32_MAX) && agrees(UINT32_MAX));
    }
    else
    {
        lh_test_require(test, !strcmp(selected, "range"));
        lh_test_require(test, !cnor_fs_clock_seconds(0, NULL));
        lh_test_require(test, !cnor_fs_clock_seconds((int64_t)INT32_MIN - 1, &result));
        lh_test_require(test, !cnor_fs_clock_seconds((int64_t)UINT32_MAX + 1, &result));
        lh_test_require(test, result.date.year == 1u && result.date.day == 3u &&
                                  result.time.second == 6u);
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.clock", "days", run_case),
    lh_test_entry_initializer("fs.clock", "range", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
