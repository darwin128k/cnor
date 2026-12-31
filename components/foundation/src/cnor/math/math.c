/**
 * @file
 * @brief Checked unsigned operations using no division or platform runtime.
 */
#include "cnor/math.h"

cnor_bool_t
cnor_math_range_size(cnor_size_t extent, cnor_size_t offset, cnor_size_t size)
{
    return offset <= extent && size <= extent - offset;
}

cnor_bool_t
cnor_math_range_u64(cnor_uint64_t extent, cnor_uint64_t offset, cnor_uint64_t size)
{
    return offset <= extent && size <= extent - offset;
}

cnor_bool_t
cnor_math_add_u64(cnor_uint64_t left, cnor_uint64_t right, cnor_uint64_t *result)
{
    if (!result || right > CNOR_UINT64_MAX - left)
    {
        return CNOR_FALSE;
    }
    *result = left + right;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_math_multiply_size(cnor_size_t left, cnor_size_t right, cnor_size_t *result)
{
    if (!result)
    {
        return CNOR_FALSE;
    }
    cnor_size_t product = 0;
    while (right)
    {
        if (right & 1u)
        {
            if (left > CNOR_SIZE_MAX - product)
            {
                return CNOR_FALSE;
            }
            product += left;
        }
        right >>= 1u;
        if (right)
        {
            if (left > CNOR_SIZE_MAX - left)
            {
                return CNOR_FALSE;
            }
            left += left;
        }
    }
    *result = product;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_math_multiply_u64(cnor_uint64_t left, cnor_uint64_t right, cnor_uint64_t *result)
{
    if (!result)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t product = 0;
    while (right)
    {
        if (right & 1u)
        {
            if (left > CNOR_UINT64_MAX - product)
            {
                return CNOR_FALSE;
            }
            product += left;
        }
        right >>= 1u;
        if (right)
        {
            if (left > CNOR_UINT64_MAX - left)
            {
                return CNOR_FALSE;
            }
            left += left;
        }
    }
    *result = product;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_math_align_up_u64(cnor_uint64_t value, cnor_uint64_t alignment, cnor_uint64_t *result)
{
    if (!result || !alignment || (alignment & (alignment - 1u)))
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t mask = alignment - 1u;
    cnor_uint64_t padding = (alignment - (value & mask)) & mask;
    if (padding > CNOR_UINT64_MAX - value)
    {
        return CNOR_FALSE;
    }
    *result = value + padding;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_math_align_up_size(cnor_size_t value, cnor_size_t alignment, cnor_size_t *result)
{
    if (!result || !alignment || (alignment & (alignment - 1u)))
    {
        return CNOR_FALSE;
    }
    cnor_size_t mask = alignment - 1u;
    cnor_size_t padding = (alignment - (value & mask)) & mask;
    if (padding > CNOR_SIZE_MAX - value)
    {
        return CNOR_FALSE;
    }
    *result = value + padding;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_math_pow2_shift_u32(cnor_uint32_t value, cnor_uint32_t *shift)
{
    if (!shift || !value || (value & (value - 1u)))
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t count = 0;
    while (value > 1u)
    {
        value >>= 1u;
        ++count;
    }
    *shift = count;
    return CNOR_TRUE;
}
