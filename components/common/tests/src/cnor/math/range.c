/**
 * @file
 * @brief Boundary checks for interval validation.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/math/range.h"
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
 * @brief Run selected arithmetic check.
 * @param[in] argc Argument count.
 * @param[in] argv Test case name.
 * @return Zero for success, one for failure.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    if (!strcmp(argv[1], "range_size"))
    {
        CHECK(cnor_math_range_size(8, 2, 6));
        CHECK(cnor_math_range_size(0, 0, 0));
        CHECK(cnor_math_range_size(SIZE_MAX, SIZE_MAX, 0));
        CHECK(!cnor_math_range_size(8, 9, 0));
        CHECK(!cnor_math_range_size(SIZE_MAX, SIZE_MAX, 1));
        CHECK(!cnor_math_range_size(8, 2, SIZE_MAX));
    }
    else if (!strcmp(argv[1], "range_u64"))
    {
        CHECK(cnor_math_range_u64(UINT64_MAX, UINT64_MAX - 2, 2));
        CHECK(cnor_math_range_u64(0, 0, 0));
        CHECK(!cnor_math_range_u64(UINT64_MAX, UINT64_MAX, 1));
        CHECK(!cnor_math_range_u64(7, 8, 0));
        CHECK(!cnor_math_range_u64(7, 1, UINT64_MAX));
    }
    else
    {
        return 1;
    }
    return 0;
}
