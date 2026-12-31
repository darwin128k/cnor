/**
 * @file lh/math/pow2/test.c
 * @brief Verify powers of two and neighboring non-powers at every word width.
 */
#include "lh/math/pow2.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/limits.h"
#include "lh/null.h"

/**
 * @brief Check all representable powers and adjacent non-powers.
 * @return Zero for success.
 */
static int
lh_math_pow2_verify_u32(void)
{
    lh_uint32_t value = 1u;
    if (lh_math_pow2_is_u32(0u) || lh_math_pow2_is_u32(LH_UINT32_MAX))
    {
        return 1;
    }
    for (;;)
    {
        if (!lh_math_pow2_is_u32(value) || (value > 2u && lh_math_pow2_is_u32(value - 1u)) ||
            (value > 1u && lh_math_pow2_is_u32(value + 1u)))
        {
            return 2;
        }
        if (value > LH_UINT32_MAX / 2u)
        {
            break;
        }
        value *= 2u;
    }
    return 0;
}

/**
 * @brief Check all representable powers and adjacent non-powers.
 * @return Zero for success.
 */
static int
lh_math_pow2_verify_u64(void)
{
    lh_uint64_t value = 1u;
    if (lh_math_pow2_is_u64(0u) || lh_math_pow2_is_u64(LH_UINT64_MAX))
    {
        return 1;
    }
    for (;;)
    {
        if (!lh_math_pow2_is_u64(value) || (value > 2u && lh_math_pow2_is_u64(value - 1u)) ||
            (value > 1u && lh_math_pow2_is_u64(value + 1u)))
        {
            return 2;
        }
        if (value > LH_UINT64_MAX / 2u)
        {
            break;
        }
        value *= 2u;
    }
    return 0;
}

/**
 * @brief Check all representable powers and adjacent non-powers.
 * @return Zero for success.
 */
static int
lh_math_pow2_verify_size(void)
{
    lh_size_t value = 1u;
    if (lh_math_pow2_is_size(0u) || lh_math_pow2_is_size(LH_SIZE_MAX))
    {
        return 1;
    }
    for (;;)
    {
        if (!lh_math_pow2_is_size(value) || (value > 2u && lh_math_pow2_is_size(value - 1u)) ||
            (value > 1u && lh_math_pow2_is_size(value + 1u)))
        {
            return 2;
        }
        if (value > LH_SIZE_MAX / 2u)
        {
            break;
        }
        value *= 2u;
    }
    return 0;
}

/**
 * @brief Check every exact shift, rejected values and unchanged output.
 * @return Zero for success.
 */
static int
lh_math_pow2_verify_shift(void)
{
    lh_uint32_t shift = 17u;
    if (lh_math_pow2_shift_u32(0u, &shift) || lh_math_pow2_shift_u32(3u, &shift) || shift != 17u ||
        lh_math_pow2_shift_u32(1u, LH_NULL))
    {
        return 1;
    }
    for (lh_uint32_t expected = 0u; expected < 32u; ++expected)
    {
        if (!lh_math_pow2_shift_u32((lh_uint32_t)1u << expected, &shift) || shift != expected)
        {
            return 2;
        }
    }
    return 0;
}

/**
 * @brief Check native and both fixed-width predicates and shifts.
 * @return Zero for success.
 */
int
main(void)
{
    return lh_math_pow2_verify_u32() || lh_math_pow2_verify_u64() || lh_math_pow2_verify_size() ||
           lh_math_pow2_verify_shift();
}
