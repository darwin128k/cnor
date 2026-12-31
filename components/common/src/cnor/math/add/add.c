/**
 * @file
 * @brief Reject unrepresentable sums before adding.
 */
#include "cnor/math/add.h"
#include "lh/core/numeric/fixed/limits.h"

lh_bool_t
cnor_math_add_u64(lh_u64_t left, lh_u64_t right, lh_u64_t *result)
{
    if (!result || right > LH_U64_T_MAX - left)
    {
        return lh_bool_false;
    }
    *result = left + right;
    return lh_bool_true;
}
