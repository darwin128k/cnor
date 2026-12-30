/**
 * @file
 * @brief Boundary and overflow checks for unsigned arithmetic helpers.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/math.h"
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
    else if (!strcmp(argv[1], "add"))
    {
        uint64_t out = 0;
        CHECK(cnor_math_add_u64(UINT64_MAX - 1, 1, &out) && out == UINT64_MAX);
        CHECK(!cnor_math_add_u64(UINT64_MAX, 1, &out) && out == UINT64_MAX);
        CHECK(!cnor_math_add_u64(0, 0, NULL));
        CHECK(cnor_math_add_u64(0, 0, &out) && out == 0);
    }
    else if (!strcmp(argv[1], "multiply"))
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
        uint64_t out = 42;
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
    else if (!strcmp(argv[1], "align_u64"))
    {
        uint64_t out = 0;
        CHECK(cnor_math_align_up_u64(5, 4, &out) && out == 8);
        CHECK(cnor_math_align_up_u64(8, 4, &out) && out == 8);
        CHECK(cnor_math_align_up_u64(0, 4, &out) && out == 0);
        CHECK(cnor_math_align_up_u64(UINT64_MAX, 1, &out) && out == UINT64_MAX);
        CHECK(cnor_math_align_up_u64(UINT64_MAX - 1, 2, &out) && out == UINT64_MAX - 1);
        /* An odd maximum cannot reach the next even boundary without overflow. */
        CHECK(!cnor_math_align_up_u64(UINT64_MAX, 2, &out) && out == UINT64_MAX - 1);
        CHECK(!cnor_math_align_up_u64(UINT64_MAX, 4, &out) && out == UINT64_MAX - 1);
        CHECK(!cnor_math_align_up_u64(5, 0, &out) && out == UINT64_MAX - 1);
        CHECK(!cnor_math_align_up_u64(5, 3, &out) && out == UINT64_MAX - 1);
        CHECK(!cnor_math_align_up_u64(0, 1, NULL));
    }
    else if (!strcmp(argv[1], "align"))
    {
        size_t out = 0;
        CHECK(cnor_math_align_up_size(5, 4, &out) && out == 8);
        CHECK(cnor_math_align_up_size(8, 4, &out) && out == 8);
        CHECK(!cnor_math_align_up_size(SIZE_MAX, 2, &out) && out == 8);
        CHECK(!cnor_math_align_up_size(5, 0, &out) && out == 8);
        CHECK(!cnor_math_align_up_size(5, 3, &out) && out == 8);
        CHECK(cnor_math_align_up_size(SIZE_MAX, 1, &out) && out == SIZE_MAX);
        CHECK(cnor_math_align_up_size(SIZE_MAX - 1, 2, &out) && out == SIZE_MAX - 1);
        CHECK(!cnor_math_align_up_size(0, 1, NULL));
        CHECK(cnor_math_align_up_size(0, 4, &out) && out == 0);
    }
    else if (!strcmp(argv[1], "shift"))
    {
        uint32_t shift = 17;
        CHECK(!cnor_math_pow2_shift_u32(0, &shift) && shift == 17);
        CHECK(!cnor_math_pow2_shift_u32(3, &shift) && shift == 17);
        CHECK(!cnor_math_pow2_shift_u32(1, NULL));
        CHECK(cnor_math_pow2_shift_u32(1, &shift) && shift == 0);
        CHECK(cnor_math_pow2_shift_u32(UINT32_C(0x80000000), &shift) && shift == 31);
    }
    else
    {
        return 1;
    }
    return 0;
}
