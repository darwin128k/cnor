/**
 * @file
 * @brief Hosted memory-mapped NOR adapter tests using ordinary read-only bytes.
 */
#include "adapters/hardware/flash/nor/mapped/mapped.h"
#include "cnor/dev/flash/nor.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>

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
 * @brief Execute a mapped-array read test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown test.
 */
int
main(int argc, char **argv)
{
    const uint8_t array[] = {3, 5, 7, 9};
    uint8_t output[] = {0xa5, 0xa5, 0xa5, 0xa5};
    cnor_flash_nor_mapped_t mapped;
    CHECK(argc == 2);
    CHECK(cnor_flash_nor_mapped_init(&mapped, (lh_uaddr_t)array, sizeof(array)));
    if (!strcmp(argv[1], "read"))
    {
        CHECK(cnor_dev_flash_nor_read(&mapped.nor, 1, output + 1, 2));
        CHECK(output[0] == 0xa5 && output[1] == 5 && output[2] == 7 && output[3] == 0xa5);
        CHECK(cnor_dev_flash_nor_read(&mapped.nor, 4, NULL, 0));
        CHECK(!cnor_dev_flash_nor_read(&mapped.nor, 3, output, 2));
        CHECK(array[0] == 3 && array[1] == 5 && array[2] == 7 && array[3] == 9);
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_flash_nor_mapped_init(NULL, (lh_uaddr_t)array, sizeof(array)));
        CHECK(!cnor_flash_nor_mapped_init(&mapped, 0, sizeof(array)));
        CHECK(!cnor_flash_nor_mapped_init(&mapped, (lh_uaddr_t)array, 0));
        CHECK(!cnor_flash_nor_mapped_init(&mapped, UINTPTR_MAX, 2));
        CHECK(mapped.base == (lh_uaddr_t)array && mapped.nor.context == &mapped);
        CHECK(!mapped.nor.read(mapped.nor.context, UINT64_MAX, output, 1));
        CHECK(output[0] == 0xa5);
    }
    else
    {
        return 2;
    }
    return 0;
}
