/**
 * @file
 * @brief Tests of the choice of a test through a command line.
 */
#include "cnor/test/machine/name.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include "lh/core/null.h"
#include <string.h>

/**
 * @brief Without the word all cases run.
 * @param[in,out] test Running test.
 */
static void
test_missing(lh_test_t *test)
{
    lh_test_check(test, !cnor_test_machine_name(lh_null));
    lh_test_check(test, !cnor_test_machine_name(""));
    lh_test_check(test, !cnor_test_machine_name("test="));
    lh_test_check(test, !cnor_test_machine_name("image.elf test="));
    lh_test_check(test, !cnor_test_machine_name("/a/test.elf tes"));
}

/**
 * @brief The word is found after others, but only at the beginning of a word.
 * @param[in,out] test Running test.
 */
static void
test_found(lh_test_t *test)
{
    lh_test_check(test, !strcmp(cnor_test_machine_name("test=fs.fat16.*"), "fs.fat16.*"));
    lh_test_check(test, !strcmp(cnor_test_machine_name("/a b/c.elf test=--list"), "--list"));
    lh_test_check(test,
                  !strcmp(cnor_test_machine_name("/a test=b/c.elf test=irq.mask"), "irq.mask"));
    lh_test_check(test, !cnor_test_machine_name("/latest=1/c.elf"));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("test.name", "missing", test_missing),
    lh_test_entry_initializer("test.name", "found", test_found),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
