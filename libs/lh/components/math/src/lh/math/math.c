/**
 * @file
 * @brief Checked unsigned operations using no division or platform runtime.
 */
#include "lh/size/limits.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/math.h"

lh_bool_t
lh_math_range_size(lh_size_t extent, lh_size_t offset, lh_size_t size)
{
    return offset <= extent && size <= extent - offset;
}

lh_bool_t
lh_math_range_u64(lh_uint64_t extent, lh_uint64_t offset, lh_uint64_t size)
{
    return offset <= extent && size <= extent - offset;
}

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

lh_bool_t
lh_math_align_up_u64(lh_uint64_t value, lh_uint64_t alignment, lh_uint64_t *result)
{
    if (!result || !alignment || (alignment & (alignment - 1u)))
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
    if (!result || !alignment || (alignment & (alignment - 1u)))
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

lh_bool_t
lh_math_pow2_shift_u32(lh_uint32_t value, lh_uint32_t *shift)
{
    if (!shift || !value || (value & (value - 1u)))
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
