/**
 * @file
 * @brief Boundary and overflow checks for multiplication.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/math/multiply.h"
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
    if (!strcmp(argv[1], "multiply"))
    {
        size_t out = 42;
        CHECK(cnor_math_multiply_size(0, SIZE_MAX, &out) && out == 0);
        CHECK(cnor_math_multiply_size(SIZE_MAX, 0, &out) && out == 0);
        CHECK(cnor_math_multiply_size(7, 9, &out) && out == 63);
        CHECK(cnor_math_multiply_size(SIZE_MAX, 1, &out) && out == SIZE_MAX);
        CHECK(cnor_math_multiply_size(1, SIZE_MAX, &out) && out == SIZE_MAX);
        CHECK(!cnor_math_multiply_size(SIZE_MAX, 2, &out) && out == SIZE_MAX);
        CHECK(!cnor_math_multiply_size(2, SIZE_MAX, &out) && out == SIZE_MAX);
        CHECK(cnor_math_multiply_size(SIZE_MAX / 3, 3, &out) && out == (SIZE_MAX / 3) * 3);
        CHECK(!cnor_math_multiply_size(SIZE_MAX / 3 + 1, 3, &out));
        CHECK(!cnor_math_multiply_size(0, 0, NULL));
    }
    else if (!strcmp(argv[1], "multiply_u64"))
    {
        lh_u64_t out = 42;
        CHECK(cnor_math_multiply_u64(0, UINT64_MAX, &out) && out == 0);
        CHECK(cnor_math_multiply_u64(UINT64_MAX, 0, &out) && out == 0);
        CHECK(cnor_math_multiply_u64(7, 9, &out) && out == 63);
        CHECK(cnor_math_multiply_u64(UINT64_MAX, 1, &out) && out == UINT64_MAX);
        CHECK(cnor_math_multiply_u64(1, UINT64_MAX, &out) && out == UINT64_MAX);
        CHECK(!cnor_math_multiply_u64(UINT64_MAX, 2, &out) && out == UINT64_MAX);
        CHECK(!cnor_math_multiply_u64(2, UINT64_MAX, &out) && out == UINT64_MAX);
        CHECK(cnor_math_multiply_u64(UINT64_MAX / 3, 3, &out) && out == (UINT64_MAX / 3) * 3);
        CHECK(!cnor_math_multiply_u64(UINT64_MAX / 3 + 1, 3, &out));
        CHECK(!cnor_math_multiply_u64(0, 0, NULL));
        CHECK(cnor_math_multiply_u64(0, 0, &out) && out == 0);
    }
    else
    {
        return 1;
    }
    return 0;
}
