/**
 * @file
 * @brief Hosted time-slice accounting tests.
 */
#include "cnor/scheduler/quantum.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>

/**
 * @brief Execute the selected time-slice test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_quantum_t quantum;
    lh_test_require(test, cnor_quantum_init(&quantum, 3));
    if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_quantum_init(&quantum, 0));
        lh_test_require(test, !cnor_quantum_init(NULL, 3));
        lh_test_require(test, !cnor_quantum_tick(NULL));
    }
    else if (!strcmp(selected, "budget"))
    {
        lh_test_require(test, !cnor_quantum_tick(&quantum));
        lh_test_require(test, !cnor_quantum_tick(&quantum));
        lh_test_require(test, cnor_quantum_tick(&quantum));
        lh_test_require(test, quantum.remaining == 0);
    }
    else if (!strcmp(selected, "reset"))
    {
        lh_test_require(test, !cnor_quantum_tick(&quantum));
        cnor_quantum_reset(&quantum);
        lh_test_require(test, quantum.remaining == 3);
        lh_test_require(test, !cnor_quantum_tick(&quantum));
        lh_test_require(test, !cnor_quantum_tick(&quantum));
        lh_test_require(test, cnor_quantum_tick(&quantum));
    }
    else if (!strcmp(selected, "single"))
    {
        lh_test_require(test, cnor_quantum_init(&quantum, 1));
        lh_test_require(test, cnor_quantum_tick(&quantum));
        lh_test_require(test, !cnor_quantum_tick(&quantum));
        cnor_quantum_reset(&quantum);
        lh_test_require(test, cnor_quantum_tick(&quantum));
    }
    else if (!strcmp(selected, "saturation"))
    {
        lh_test_require(test, cnor_quantum_init(&quantum, 1));
        lh_test_require(test, cnor_quantum_tick(&quantum));
        for (unsigned i = 0; i < 10; ++i)
        {
            lh_test_require(test, !cnor_quantum_tick(&quantum) && quantum.remaining == 0);
        }
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("quantum", "invalid", run_case),
    lh_test_entry_initializer("quantum", "budget", run_case),
    lh_test_entry_initializer("quantum", "reset", run_case),
    lh_test_entry_initializer("quantum", "single", run_case),
    lh_test_entry_initializer("quantum", "saturation", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
