/**
 * @file lh/math/align/align.c
 * @brief Derive alignment relations from the low bits below a power of two.
 */
#include "lh/math/align.h"
#include "lh/math/pow2.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/limits.h"

lh_bool_t
lh_math_align_is_u64(lh_uint64_t value, lh_uint64_t alignment)
{
    return lh_math_align_offset_u64(value, alignment) == 0u;
}

lh_uint64_t
lh_math_align_offset_u64(lh_uint64_t value, lh_uint64_t alignment)
{
    return value & (alignment - 1u);
}

lh_uint64_t
lh_math_align_down_u64(lh_uint64_t value, lh_uint64_t alignment)
{
    return value - lh_math_align_offset_u64(value, alignment);
}

lh_bool_t
lh_math_align_up_u64(lh_uint64_t value, lh_uint64_t alignment, lh_uint64_t *result)
{
    if (!result || !lh_math_pow2_is_u64(alignment))
    {
        return LH_FALSE;
    }
    lh_uint64_t mask = alignment - 1u;
    lh_uint64_t padding = (alignment - (value & mask)) & mask;
    if (padding > LH_UINT64_MAX - value)
    {
        return LH_FALSE;
    }
    *result = value + padding;
    return LH_TRUE;
}

lh_bool_t
lh_math_align_up_size(lh_size_t value, lh_size_t alignment, lh_size_t *result)
{
    if (!result || !lh_math_pow2_is_size(alignment))
    {
        return LH_FALSE;
    }
    lh_size_t mask = alignment - 1u;
    lh_size_t padding = (alignment - (value & mask)) & mask;
    if (padding > LH_SIZE_MAX - value)
    {
        return LH_FALSE;
    }
    *result = value + padding;
    return LH_TRUE;
}
