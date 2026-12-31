/**
 * @file lh/math/add/add.c
 * @brief Reject unrepresentable sums before adding.
 */
#include "lh/math/add.h"
#include "lh/numeric/fixed/limits.h"

lh_bool_t
lh_math_add_u64(lh_uint64_t left, lh_uint64_t right, lh_uint64_t *result)
{
    if (!result || right > LH_UINT64_MAX - left)
    {
        return LH_FALSE;
    }
    *result = left + right;
    return LH_TRUE;
}
