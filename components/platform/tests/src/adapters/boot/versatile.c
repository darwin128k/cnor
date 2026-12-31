/**
 * @file
 * @brief Hosted direct-load ARM memory handoff tests.
 */
#include "adapters/boot/versatile/handoff.h"
#include "cnor/boot.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Fail the current test if a condition is false.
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
 * @brief Execute the selected direct-load handoff test.
 * @param[in] argc Argument count.
 * @param[in] argv Name of the selected test.
 * @return Zero for success, nonzero otherwise.
 */
int
main(int argc, char **argv)
{
    cnor_memory_range_t ranges[CNOR_VERSATILE_BOOT_RANGES];
    cnor_boot_info_t boot;
    CHECK(argc == 2);
    if (!strcmp(argv[1], "valid"))
    {
        CHECK(cnor_versatile_handoff(0x2000000, 0x18000, ranges, &boot));
        CHECK(cnor_boot_validate(&boot) && !boot.framebuffer);
        CHECK(ranges[0].kind == CNOR_MEMORY_RESERVED && ranges[0].base == 0 &&
              ranges[0].size == 0x18000);
        CHECK(ranges[1].kind == CNOR_MEMORY_AVAILABLE && ranges[1].base == 0x18000 &&
              ranges[1].size == 0x2000000 - 0x18000);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_versatile_handoff(0x2000000, 0, ranges, &boot));
        CHECK(!cnor_versatile_handoff(0x18000, 0x18000, ranges, &boot));
        CHECK(!cnor_versatile_handoff(0x10000, 0x18000, ranges, &boot));
        CHECK(!cnor_versatile_handoff(0x2000000, 0x18000, NULL, &boot));
        CHECK(!cnor_versatile_handoff(0x2000000, 0x18000, ranges, NULL));
    }
    else if (!strcmp(argv[1], "edge"))
    {
        CHECK(cnor_versatile_handoff(UINT64_MAX, UINT64_MAX - 1u, ranges, &boot));
        CHECK(ranges[1].size == 1 && cnor_boot_validate(&boot));
    }
    else
    {
        return 2;
    }
    return 0;
}
