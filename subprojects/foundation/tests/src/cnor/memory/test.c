/**
 * @file
 * @brief Independent memory-operation boundary tests.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/memory/bytes.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Fail the current test at a false assertion.
 */
#ifndef CHECK
#    define CHECK(x)                                                                               \
        do                                                                                         \
        {                                                                                          \
            if (!(x))                                                                              \
            {                                                                                      \
                fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Run selected memory-operation test.
 * @param[in] argc Argument count.
 * @param[in] argv Test case name.
 * @return Zero for success, one for failure.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    const uint8_t source[] = {0x11, 0x00, 0x80, 0xff};
    uint8_t dest[] = {0x55, 0x55, 0x55, 0x55, 0x55, 0x55};
    if (!strcmp(argv[1], "copy"))
    {
        cnor_memory_bytes_copy(dest + 1, source, sizeof(source));
        CHECK(!memcmp(dest + 1, source, sizeof(source)));
        CHECK(dest[0] == 0x55 && dest[5] == 0x55);
    }
    else if (!strcmp(argv[1], "fill"))
    {
        cnor_memory_bytes_fill(dest + 1, 0xfe, sizeof(source));
        for (size_t i = 1; i < sizeof(dest) - 1; ++i)
        {
            CHECK(dest[i] == 0xfe);
        }
        CHECK(dest[0] == 0x55 && dest[5] == 0x55);
    }
    else if (!strcmp(argv[1], "zero"))
    {
        cnor_memory_bytes_fill(dest + 1, 0, sizeof(source));
        CHECK(cnor_memory_bytes_is_zero(dest + 1, sizeof(source)));
        CHECK(!cnor_memory_bytes_is_zero(dest, sizeof(dest)));
        dest[4] = 0xff;
        CHECK(!cnor_memory_bytes_is_zero(dest + 1, sizeof(source)));
        CHECK(!cnor_memory_bytes_is_zero(NULL, 1));
    }
    else if (!strcmp(argv[1], "equal"))
    {
        uint8_t other[] = {0x11, 0x00, 0x80, 0xff};
        CHECK(cnor_memory_bytes_equal(source, source, sizeof(source)));
        CHECK(cnor_memory_bytes_equal(source, other, sizeof(source)));
        CHECK(!cnor_memory_bytes_equal(source, other + 1, sizeof(source)));
        other[3] ^= 0x01u;
        CHECK(!cnor_memory_bytes_equal(source, other, sizeof(source)));
        CHECK(cnor_memory_bytes_equal(source, other, 3));
    }
    else if (!strcmp(argv[1], "equal_edges"))
    {
        uint8_t other[] = {0x11, 0x00, 0x80, 0xff};
        CHECK(cnor_memory_bytes_equal(NULL, NULL, 0));
        CHECK(cnor_memory_bytes_equal(source, NULL, 0));
        CHECK(cnor_memory_bytes_equal(NULL, other, 0));
        CHECK(!cnor_memory_bytes_equal(NULL, other, 1));
        CHECK(!cnor_memory_bytes_equal(source, NULL, 1));
        CHECK(!cnor_memory_bytes_equal(NULL, NULL, 1));
        CHECK(cnor_memory_bytes_equal(source, other, 0));
    }
    else if (!strcmp(argv[1], "empty"))
    {
        cnor_memory_bytes_copy(NULL, NULL, 0);
        cnor_memory_bytes_fill(NULL, 0, 0);
        CHECK(cnor_memory_bytes_is_zero(NULL, 0));
        CHECK(cnor_memory_bytes_is_zero(dest, 0));
    }
    else
    {
        return 1;
    }
    return 0;
}
