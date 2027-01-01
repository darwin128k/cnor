/**
 * @file
 * @brief Hosted DB2010 prepared-state handoff validation.
 */
#include "adapters/boot/db2010/handoff.h"
#include "cnor/boot.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Execute the selected DB2010 handoff test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_memory_range_t ranges[CNOR_DB2010_BOOT_RANGES];
    cnor_boot_info_t boot;
    lh_u64_t image_end = (lh_u64_t)CNOR_DB2010_RAM_BASE + 0x20000u;
    if (!strcmp(selected, "valid"))
    {
        lh_test_require(test, cnor_db2010_handoff(image_end, ranges, &boot));
        lh_test_require(test, cnor_boot_validate(&boot) && !boot.framebuffer);
        lh_test_require(test,
                        boot.memory == ranges && boot.memory_count == CNOR_DB2010_BOOT_RANGES);
        lh_test_require(test, ranges[0].base == 0 && ranges[0].size == CNOR_DB2010_ITCM_BYTES &&
                                  ranges[0].kind == CNOR_MEMORY_RESERVED);
        lh_test_require(test, ranges[1].base == CNOR_DB2010_RAM_BASE &&
                                  ranges[1].kind == CNOR_MEMORY_RESERVED &&
                                  ranges[1].base + ranges[1].size == image_end);
        lh_test_require(test, ranges[2].base == image_end &&
                                  ranges[2].kind == CNOR_MEMORY_AVAILABLE &&
                                  ranges[2].base + ranges[2].size ==
                                      CNOR_DB2010_RAM_BASE + CNOR_DB2010_RAM_BYTES);
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_db2010_handoff(image_end, NULL, &boot));
        lh_test_require(test, !cnor_db2010_handoff(image_end, ranges, NULL));
        lh_test_require(test, !cnor_db2010_handoff(CNOR_DB2010_RAM_BASE, ranges, &boot));
        lh_test_require(test, !cnor_db2010_handoff(CNOR_DB2010_RAM_BASE - 1u, ranges, &boot));
        lh_test_require(test, !cnor_db2010_handoff(CNOR_DB2010_RAM_BASE + CNOR_DB2010_RAM_BYTES,
                                                   ranges, &boot));
        lh_test_require(test, !cnor_db2010_handoff(UINT64_MAX, ranges, &boot));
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
    lh_test_entry_initializer("db2010", "valid", run_case),
    lh_test_entry_initializer("db2010", "invalid", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
