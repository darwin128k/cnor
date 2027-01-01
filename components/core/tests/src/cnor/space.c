/**
 * @file
 * @brief Hosted address-space switcher tests.
 */
#include "cnor/memory/space.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <stddef.h>
#include <stdbool.h>

/**
 * @brief Test-only selected native address space.
 */
static void *active;
/**
 * @brief Number of native selections.
 */
static unsigned calls;
/**
 * @brief Inject a failed hardware switch.
 */
static lh_bool_t fail;

/**
 * @brief Mock native selection transaction.
 * @param[in,out] previous Active context.
 * @param[in,out] next Requested context.
 * @return true unless an inconsistent or injected transition is requested.
 */
static lh_bool_t
select_space(void *previous, void *next)
{
    ++calls;
    if (previous != active || fail)
    {
        return false;
    }
    active = next;
    return true;
}

/**
 * @brief Verify initialization, selection, no-op, rollback and deselection.
 * @param[in,out] test Running test.
 */
static void
test_selection(lh_test_t *test)
{
    cnor_space_t cpu;
    int a, b;
    lh_test_require(test, !cnor_space_init(NULL, select_space) && !cnor_space_init(&cpu, NULL));
    lh_test_require(test, cnor_space_init(&cpu, select_space));
    lh_test_require(test, cnor_space_select(&cpu, NULL) && !calls);
    lh_test_require(test, cnor_space_select(&cpu, &a) && active == &a && calls == 1);
    lh_test_require(test, cnor_space_select(&cpu, &a) && calls == 1);
    fail = true;
    lh_test_require(test, !cnor_space_select(&cpu, &b));
    lh_test_require(test, cpu.active == &a && active == &a && calls == 2);
    fail = false;
    lh_test_require(test, cnor_space_select(&cpu, &b) && active == &b && cpu.active == &b);
    lh_test_require(test, cnor_space_select(&cpu, NULL) && !active && !cpu.active && calls == 4);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("space", "selection", test_selection),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
