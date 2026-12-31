/**
 * @file lh/math/pow2/pow2.c
 * @brief Detect exactly one set bit using native bitwise arithmetic.
 */
#include "lh/math/pow2.h"
#include "lh/math/bit.h"

lh_bool_t
lh_math_pow2_is_u32(lh_uint32_t value)
{
    return value != 0u && LH_MATH_BIT_AND(value, value - 1u) == 0u;
}

lh_bool_t
lh_math_pow2_is_u64(lh_uint64_t value)
{
    return value != 0u && LH_MATH_BIT_AND(value, value - 1u) == 0u;
}

lh_bool_t
lh_math_pow2_is_size(lh_size_t value)
{
    return value != 0u && LH_MATH_BIT_AND(value, value - 1u) == 0u;
}

lh_bool_t
lh_math_pow2_shift_u32(lh_uint32_t value, lh_uint32_t *shift)
{
    if (!shift || !lh_math_pow2_is_u32(value))
    {
        return LH_FALSE;
    }
    lh_uint32_t count = 0;
    while (value > 1u)
    {
        value >>= 1u;
        ++count;
    }
    *shift = count;
    return LH_TRUE;
}
