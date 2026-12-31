/**
 * @file
 * @brief Zero byte range tests.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/bytes.h"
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
 * @brief Run selected byte range test.
 * @param[in] argc Argument count.
 * @param[in] argv Test case name.
 * @return Zero for success, one for failure.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    uint8_t data[] = {0x55, 0x00, 0x00, 0x00, 0x00, 0x55};
    if (!strcmp(argv[1], "zero"))
    {
        CHECK(cnor_bytes_is_zero(data + 1, 4));
        CHECK(!cnor_bytes_is_zero(data, sizeof(data)));
        data[4] = 0xff;
        CHECK(!cnor_bytes_is_zero(data + 1, 4));
        CHECK(!cnor_bytes_is_zero(NULL, 1));
    }
    else if (!strcmp(argv[1], "empty"))
    {
        CHECK(cnor_bytes_is_zero(NULL, 0));
        CHECK(cnor_bytes_is_zero(data, 0));
    }
    else
    {
        return 1;
    }
    return 0;
}
