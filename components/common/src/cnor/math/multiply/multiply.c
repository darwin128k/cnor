/**
 * @file
 * @brief Multiply by shifts and additions, without division or platform runtime.
 */
#include "cnor/math/multiply.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size/limits.h"

lh_bool_t
cnor_math_multiply_size(lh_usize_t left, lh_usize_t right, lh_usize_t *result)
{
    if (!result)
    {
        return lh_bool_false;
    }
    lh_usize_t product = 0;
    while (right)
    {
        if (right & 1u)
        {
            if (left > LH_USIZE_T_MAX - product)
            {
                return lh_bool_false;
            }
            product += left;
        }
        right >>= 1u;
        if (right)
        {
            if (left > LH_USIZE_T_MAX - left)
            {
                return lh_bool_false;
            }
            left += left;
        }
    }
    *result = product;
    return lh_bool_true;
}

lh_bool_t
cnor_math_multiply_u64(lh_u64_t left, lh_u64_t right, lh_u64_t *result)
{
    if (!result)
    {
        return lh_bool_false;
    }
    lh_u64_t product = 0;
    while (right)
    {
        if (right & 1u)
        {
            if (left > LH_U64_T_MAX - product)
            {
                return lh_bool_false;
            }
            product += left;
        }
        right >>= 1u;
        if (right)
        {
            if (left > LH_U64_T_MAX - left)
            {
                return lh_bool_false;
            }
            left += left;
        }
    }
    *result = product;
    return lh_bool_true;
}
