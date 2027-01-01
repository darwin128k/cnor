/**
 * @file
 * @brief Hosted direct-load ARM memory handoff tests.
 */
#include "adapters/boot/versatile/handoff.h"
#include "cnor/boot.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Execute the selected direct-load handoff test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_memory_range_t ranges[CNOR_VERSATILE_BOOT_RANGES];
    cnor_boot_info_t boot;
    if (!strcmp(selected, "valid"))
    {
        lh_test_require(test, cnor_versatile_handoff(0x2000000, 0x18000, ranges, &boot));
        lh_test_require(test, cnor_boot_validate(&boot) && !boot.framebuffer);
        lh_test_require(test, ranges[0].kind == CNOR_MEMORY_RESERVED && ranges[0].base == 0 &&
                                  ranges[0].size == 0x18000);
        lh_test_require(test, ranges[1].kind == CNOR_MEMORY_AVAILABLE &&
                                  ranges[1].base == 0x18000 &&
                                  ranges[1].size == 0x2000000 - 0x18000);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_versatile_handoff(0x2000000, 0, ranges, &boot));
        lh_test_require(test, !cnor_versatile_handoff(0x18000, 0x18000, ranges, &boot));
        lh_test_require(test, !cnor_versatile_handoff(0x10000, 0x18000, ranges, &boot));
        lh_test_require(test, !cnor_versatile_handoff(0x2000000, 0x18000, NULL, &boot));
        lh_test_require(test, !cnor_versatile_handoff(0x2000000, 0x18000, ranges, NULL));
    }
    else if (!strcmp(selected, "edge"))
    {
        lh_test_require(test, cnor_versatile_handoff(UINT64_MAX, UINT64_MAX - 1u, ranges, &boot));
        lh_test_require(test, ranges[1].size == 1 && cnor_boot_validate(&boot));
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
    lh_test_entry_initializer("versatile", "valid", run_case),
    lh_test_entry_initializer("versatile", "invalid", run_case),
    lh_test_entry_initializer("versatile", "edge", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
