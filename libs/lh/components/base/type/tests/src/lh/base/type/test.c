/**
 * @file lh/base/type/test.c
 * @brief Compare generic type properties against independent C library limits.
 */
#include "lh/base/type.h"
#include <limits.h>
#include <stddef.h>

/**
 * @def CHECK(expression)
 * @brief Return a nonzero test result when an assertion fails.
 * @param[in] expression Condition that must be true.
 */
#ifndef CHECK
#    define CHECK(expression)                                                                      \
        do                                                                                         \
        {                                                                                          \
            if (!(expression))                                                                     \
            {                                                                                      \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)

#endif /* CHECK */

/**
 * @brief Verify size, signedness, typed constants and highest-bit values.
 * @retval 0 All assertions passed.
 * @retval 1 At least one type property disagreed with the reference.
 */
int
main(void)
{
    int evaluation = 0;
    CHECK(LH_COMPILER_BYTE_BITS == CHAR_BIT);
    CHECK(LH_BASE_TYPE_SIZE(void *) == sizeof(void *));
    CHECK(LH_BASE_TYPE_BITS(void *) == sizeof(void *) * CHAR_BIT);
    CHECK(LH_BASE_TYPE_BITS(unsigned char) == CHAR_BIT);
    CHECK(LH_BASE_TYPE_SIZE(long double) == sizeof(long double));

    CHECK(LH_BASE_TYPE_IS_SIGNED(signed char));
    CHECK(LH_BASE_TYPE_IS_SIGNED(short));
    CHECK(LH_BASE_TYPE_IS_SIGNED(int));
    CHECK(LH_BASE_TYPE_IS_SIGNED(long));
    CHECK(LH_BASE_TYPE_IS_SIGNED(long long));
    CHECK(LH_BASE_TYPE_IS_SIGNED(char) == (CHAR_MIN < 0));
    CHECK(LH_BASE_TYPE_IS_UNSIGNED(unsigned char));
    CHECK(LH_BASE_TYPE_IS_UNSIGNED(unsigned short));
    CHECK(LH_BASE_TYPE_IS_UNSIGNED(unsigned int));
    CHECK(LH_BASE_TYPE_IS_UNSIGNED(unsigned long));
    CHECK(LH_BASE_TYPE_IS_UNSIGNED(unsigned long long));

    CHECK(LH_BASE_TYPE_NEG_ONE(unsigned char) == UCHAR_MAX);
    CHECK(LH_BASE_TYPE_NEG_ONE(unsigned short) == USHRT_MAX);
    CHECK(LH_BASE_TYPE_NEG_ONE(unsigned int) == UINT_MAX);
    CHECK(LH_BASE_TYPE_NEG_ONE(unsigned long) == ULONG_MAX);
    CHECK(LH_BASE_TYPE_NEG_ONE(unsigned long long) == ULLONG_MAX);
    CHECK(LH_BASE_TYPE_NEG_ONE(long long) == -1LL);
    CHECK(LH_BASE_TYPE_ZERO(void *) == NULL);
    CHECK(LH_BASE_TYPE_ONE(float) == 1.0f);
    CHECK(LH_BASE_TYPE_CAST(unsigned int, ++evaluation) == 1u);
    CHECK(evaluation == 1);

    CHECK(LH_BASE_TYPE_MSB_POS(unsigned char) == CHAR_BIT - 1u);
    CHECK(LH_BASE_TYPE_MSB(signed char) == SCHAR_MIN);
    CHECK(LH_BASE_TYPE_MSB(short) == SHRT_MIN);
    CHECK(LH_BASE_TYPE_MSB(int) == INT_MIN);
    CHECK(LH_BASE_TYPE_MSB(long) == LONG_MIN);
    CHECK(LH_BASE_TYPE_MSB(long long) == LLONG_MIN);
    CHECK(LH_BASE_TYPE_MSB(unsigned char) == UCHAR_MAX / 2u + 1u);
    CHECK(LH_BASE_TYPE_MSB(unsigned short) == USHRT_MAX / 2u + 1u);
    CHECK(LH_BASE_TYPE_MSB(unsigned int) == UINT_MAX / 2u + 1u);
    CHECK(LH_BASE_TYPE_MSB(unsigned long) == ULONG_MAX / 2u + 1u);
    CHECK(LH_BASE_TYPE_MSB(unsigned long long) == ULLONG_MAX / 2u + 1u);
    return 0;
}
