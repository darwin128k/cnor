/**
 * @file
 * @brief Hosted executable mapping extent and alignment tests.
 */
#include "cnor/dev/xip.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Fail the current test if an assertion fails.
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
 * @brief Execute one mapping contract test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown test.
 */
int
main(int argc, char **argv)
{
    cnor_dev_xip_t map = {0x34000000u, 32, 4};
    lh_uintptr_t result = 0xa5;
    CHECK(argc == 2);
    if (!strcmp(argv[1], "valid"))
    {
        CHECK(cnor_dev_xip_locate(&map, 28, 4, &result) && result == 0x3400001cu);
        map.base = 0;
        CHECK(cnor_dev_xip_locate(&map, 0, 4, &result) && result == 0);
    }
    else if (!strcmp(argv[1], "bounds"))
    {
        CHECK(!cnor_dev_xip_locate(&map, 32, 1, &result));
        CHECK(!cnor_dev_xip_locate(&map, 4, 0, &result));
        CHECK(!cnor_dev_xip_locate(&map, 28, 5, &result));
        CHECK(!cnor_dev_xip_locate(&map, 0, SIZE_MAX, &result));
        CHECK(result == 0xa5);
    }
    else if (!strcmp(argv[1], "alignment"))
    {
        CHECK(!cnor_dev_xip_locate(&map, 2, 4, &result));
        map.alignment = 3;
        CHECK(!cnor_dev_xip_locate(&map, 0, 4, &result));
        map.alignment = 0;
        CHECK(!cnor_dev_xip_locate(&map, 0, 4, &result));
        CHECK(result == 0xa5);
    }
    else if (!strcmp(argv[1], "overflow"))
    {
        map.base = UINTPTR_MAX - 3;
        map.length = 5;
        CHECK(!cnor_dev_xip_locate(&map, 0, 1, &result));
        map.length = 4;
        CHECK(cnor_dev_xip_locate(&map, 0, 4, &result));
        CHECK(result == UINTPTR_MAX - 3);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_dev_xip_locate(NULL, 0, 1, &result));
        CHECK(!cnor_dev_xip_locate(&map, 0, 1, NULL));
        map.length = 0;
        CHECK(!cnor_dev_xip_locate(&map, 0, 1, &result));
        CHECK(result == 0xa5);
    }
    else
    {
        return 2;
    }
    return 0;
}
