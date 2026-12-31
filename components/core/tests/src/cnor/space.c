/**
 * @file
 * @brief Hosted address-space switcher tests.
 */
#include "cnor/memory/space.h"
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
 * @return Zero for success, one for failure.
 */
int
main(void)
{
    cnor_space_t cpu;
    int a, b;
    if (cnor_space_init(NULL, select_space) || cnor_space_init(&cpu, NULL) ||
        !cnor_space_init(&cpu, select_space) || !cnor_space_select(&cpu, NULL) || calls ||
        !cnor_space_select(&cpu, &a) || active != &a || calls != 1 ||
        !cnor_space_select(&cpu, &a) || calls != 1)
    {
        return 1;
    }
    fail = true;
    if (cnor_space_select(&cpu, &b) || cpu.active != &a || active != &a || calls != 2)
    {
        return 1;
    }
    fail = false;
    return cnor_space_select(&cpu, &b) && active == &b && cpu.active == &b &&
                   cnor_space_select(&cpu, NULL) && !active && !cpu.active && calls == 4
               ? 0
               : 1;
}
