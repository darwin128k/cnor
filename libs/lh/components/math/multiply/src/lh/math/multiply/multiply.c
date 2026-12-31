/**
 * @file lh/math/multiply/multiply.c
 * @brief Multiply by shifts and additions, without division or platform runtime.
 */
#include "lh/math/multiply.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/limits.h"

lh_bool_t
lh_math_multiply_size(lh_size_t left, lh_size_t right, lh_size_t *result)
{
    if (!result)
    {
        return LH_FALSE;
    }
    lh_size_t product = 0;
    while (right)
    {
        if (right & 1u)
        {
            if (left > LH_SIZE_MAX - product)
            {
                return LH_FALSE;
            }
            product += left;
        }
        right >>= 1u;
        if (right)
        {
            if (left > LH_SIZE_MAX - left)
            {
                return LH_FALSE;
            }
            left += left;
        }
    }
    *result = product;
    return LH_TRUE;
}

lh_bool_t
lh_math_multiply_u64(lh_uint64_t left, lh_uint64_t right, lh_uint64_t *result)
{
    if (!result)
    {
        return LH_FALSE;
    }
    lh_uint64_t product = 0;
    while (right)
    {
        if (right & 1u)
        {
            if (left > LH_UINT64_MAX - product)
            {
                return LH_FALSE;
            }
            product += left;
        }
        right >>= 1u;
        if (right)
        {
            if (left > LH_UINT64_MAX - left)
            {
                return LH_FALSE;
            }
            left += left;
        }
    }
    *result = product;
    return LH_TRUE;
}
