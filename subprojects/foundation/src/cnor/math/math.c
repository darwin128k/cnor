/**
 * @file
 * @brief Checked unsigned operations using no division or platform runtime.
 */
#include "cnor/math.h"

bool
cnor_math_range_size(size_t extent, size_t offset, size_t size)
{
    return offset <= extent && size <= extent - offset;
}

bool
cnor_math_range_u64(uint64_t extent, uint64_t offset, uint64_t size)
{
    return offset <= extent && size <= extent - offset;
}

bool
cnor_math_add_u64(uint64_t left, uint64_t right, uint64_t *result)
{
    if (!result || right > UINT64_MAX - left)
    {
        return false;
    }
    *result = left + right;
    return true;
}

bool
cnor_math_multiply_size(size_t left, size_t right, size_t *result)
{
    if (!result)
    {
        return false;
    }
    size_t product = 0;
    while (right)
    {
        if (right & 1u)
        {
            if (left > SIZE_MAX - product)
            {
                return false;
            }
            product += left;
        }
        right >>= 1u;
        if (right)
        {
            if (left > SIZE_MAX - left)
            {
                return false;
            }
            left += left;
        }
    }
    *result = product;
    return true;
}

bool
cnor_math_align_up_size(size_t value, size_t alignment, size_t *result)
{
    if (!result || !alignment || (alignment & (alignment - 1u)))
    {
        return false;
    }
    size_t mask = alignment - 1u;
    size_t padding = (alignment - (value & mask)) & mask;
    if (padding > SIZE_MAX - value)
    {
        return false;
    }
    *result = value + padding;
    return true;
}

bool
cnor_math_pow2_shift_u32(uint32_t value, uint32_t *shift)
{
    if (!shift || !value || (value & (value - 1u)))
    {
        return false;
    }
    uint32_t count = 0;
    while (value > 1u)
    {
        value >>= 1u;
        ++count;
    }
    *shift = count;
    return true;
}
