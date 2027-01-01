/**
 * @file
 * @brief Tests of the console writer over semihosting with a simulated call.
 */
#include "targets/qemu/arm/semihost/console.h"
#include "targets/qemu/arm/semihost.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include "lh/core/null.h"
#include <string.h>

/**
 * @brief Room for the collected output.
 */
#ifndef OUTPUT_BYTES
#    define OUTPUT_BYTES 1024u
#endif /* OUTPUT_BYTES */

/**
 * @brief Collected output with its final zero byte.
 */
static char output[OUTPUT_BYTES];

/**
 * @brief Number of simulated calls.
 */
static lh_usize_t calls;

void
cnor_arm_semihost_write(const char *message)
{
    ++calls;
    strcat(output, message);
}

/**
 * @brief Every length around the size of a piece arrives complete and in order.
 * @param[in,out] test Running test.
 */
static void
test_lengths(lh_test_t *test)
{
    char text[OUTPUT_BYTES];
    for (lh_usize_t i = 0; i < OUTPUT_BYTES; ++i)
    {
        text[i] = (char)('a' + i % 26u);
    }
    for (lh_usize_t bytes = 1; bytes < OUTPUT_BYTES; ++bytes)
    {
        output[0] = '\0';
        calls = 0;
        lh_test_require(test, cnor_arm_semihost_console_write(lh_null, text, bytes));
        lh_test_require(test, strlen(output) == bytes && !memcmp(output, text, bytes));
        lh_test_require(test, calls >= 1);
    }
}

/**
 * @brief Bytes after the given length are not read and nothing is written for none.
 * @param[in,out] test Running test.
 */
static void
test_bounds(lh_test_t *test)
{
    output[0] = '\0';
    calls = 0;
    lh_test_check(test, cnor_arm_semihost_console_write(lh_null, "abcd", 2));
    lh_test_check(test, !strcmp(output, "ab"));
    calls = 0;
    lh_test_check(test, cnor_arm_semihost_console_write(lh_null, lh_null, 0));
    lh_test_check_eq(test, calls, 0);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("platform.semihost", "lengths", test_lengths),
    lh_test_entry_initializer("platform.semihost", "bounds", test_bounds),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
