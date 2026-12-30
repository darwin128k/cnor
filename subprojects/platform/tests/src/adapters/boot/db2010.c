/**
 * @file
 * @brief Hosted DB2010 prepared-state handoff validation.
 */
#include "adapters/boot/db2010/handoff.h"
#include "cnor/boot.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Fail the current test when a condition is false.
 * @param[in] condition Assertion expression.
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
 * @brief Execute the selected DB2010 handoff test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    cnor_memory_range_t ranges[CNOR_DB2010_BOOT_RANGES];
    cnor_boot_info_t boot;
    uint64_t image_end = (uint64_t)CNOR_DB2010_RAM_BASE + 0x20000u;
    if (!strcmp(argv[1], "valid"))
    {
        CHECK(cnor_db2010_handoff(image_end, ranges, &boot));
        CHECK(cnor_boot_validate(&boot) && !boot.framebuffer);
        CHECK(boot.memory == ranges && boot.memory_count == CNOR_DB2010_BOOT_RANGES);
        CHECK(ranges[0].base == 0 && ranges[0].size == CNOR_DB2010_ITCM_BYTES &&
              ranges[0].kind == CNOR_MEMORY_RESERVED);
        CHECK(ranges[1].base == CNOR_DB2010_RAM_BASE && ranges[1].kind == CNOR_MEMORY_RESERVED &&
              ranges[1].base + ranges[1].size == image_end);
        CHECK(ranges[2].base == image_end && ranges[2].kind == CNOR_MEMORY_AVAILABLE &&
              ranges[2].base + ranges[2].size == CNOR_DB2010_RAM_BASE + CNOR_DB2010_RAM_BYTES);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_db2010_handoff(image_end, NULL, &boot));
        CHECK(!cnor_db2010_handoff(image_end, ranges, NULL));
        CHECK(!cnor_db2010_handoff(CNOR_DB2010_RAM_BASE, ranges, &boot));
        CHECK(!cnor_db2010_handoff(CNOR_DB2010_RAM_BASE - 1u, ranges, &boot));
        CHECK(!cnor_db2010_handoff(CNOR_DB2010_RAM_BASE + CNOR_DB2010_RAM_BYTES, ranges, &boot));
        CHECK(!cnor_db2010_handoff(UINT64_MAX, ranges, &boot));
    }
    else
    {
        return 2;
    }
    return 0;
}
