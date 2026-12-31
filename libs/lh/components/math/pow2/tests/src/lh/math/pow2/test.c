/**
 * @file lh/math/pow2/test.c
 * @brief Verify powers of two and neighboring non-powers at every word width.
 */
#include "lh/math/pow2.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/limits.h"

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
 * @brief Check native and both fixed-width predicates.
 * @return Zero for success.
 */
int
main(void)
{
    return lh_math_pow2_verify_u32() || lh_math_pow2_verify_u64() || lh_math_pow2_verify_size();
}
