/**
 * @file
 * @brief Boundary and overflow checks for addition.
 */
#include <stdint.h>
#include <stddef.h>
#include "cnor/math/add.h"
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
    if (!strcmp(argv[1], "add"))
    {
        lh_u64_t out = 0;
        CHECK(cnor_math_add_u64(UINT64_MAX - 1, 1, &out) && out == UINT64_MAX);
        CHECK(!cnor_math_add_u64(UINT64_MAX, 1, &out) && out == UINT64_MAX);
        CHECK(!cnor_math_add_u64(0, 0, NULL));
        CHECK(cnor_math_add_u64(0, 0, &out) && out == 0);
    }
    else
    {
        return 1;
    }
    return 0;
}
