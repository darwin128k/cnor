/**
 * @file lh/math/align/align.c
 * @brief Derive alignment relations from the low bits below a power of two.
 */
#include "lh/math/align.h"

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
