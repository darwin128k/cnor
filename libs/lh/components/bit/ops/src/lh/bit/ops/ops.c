/**
 * @file lh/bit/ops/ops.c
 * @brief Word-width-aware bit operations built from native integer primitives.
 */
#include "lh/bit/ops.h"
#include "lh/math/bit.h"
#include "lh/numeric/fixed/limits.h"

lh_uint32_t
lh_bit_ops_mask_u32(lh_uint32_t index)
{
    return index < LH_INT32_BITS ? LH_MATH_BIT_SHL((lh_uint32_t)1u, index) : 0u;
}

lh_uint32_t
lh_bit_ops_low_mask_u32(lh_uint32_t count)
{
    if (count == 0u)
    {
        return 0u;
    }
    if (count >= LH_INT32_BITS)
    {
        return LH_UINT32_MAX;
    }
    return LH_MATH_BIT_SHR((lh_uint32_t)LH_UINT32_MAX, LH_INT32_BITS - count);
}

lh_bool_t
lh_bit_ops_test_u32(lh_uint32_t value, lh_uint32_t index)
{
    return LH_MATH_BIT_AND(value, lh_bit_ops_mask_u32(index)) != 0u;
}

lh_uint32_t
lh_bit_ops_set_u32(lh_uint32_t value, lh_uint32_t index)
{
    return LH_MATH_BIT_OR(value, lh_bit_ops_mask_u32(index));
}

lh_uint32_t
lh_bit_ops_clear_u32(lh_uint32_t value, lh_uint32_t index)
{
    return LH_MATH_BIT_AND(value, LH_MATH_BIT_NOT(lh_bit_ops_mask_u32(index)));
}

lh_uint32_t
lh_bit_ops_flip_u32(lh_uint32_t value, lh_uint32_t index)
{
    return LH_MATH_BIT_XOR(value, lh_bit_ops_mask_u32(index));
}

lh_uint64_t
lh_bit_ops_mask_u64(lh_uint32_t index)
{
    return index < LH_INT64_BITS ? LH_MATH_BIT_SHL((lh_uint64_t)1u, index) : 0u;
}

lh_uint64_t
lh_bit_ops_low_mask_u64(lh_uint32_t count)
{
    if (count == 0u)
    {
        return 0u;
    }
    if (count >= LH_INT64_BITS)
    {
        return LH_UINT64_MAX;
    }
    return LH_MATH_BIT_SHR((lh_uint64_t)LH_UINT64_MAX, LH_INT64_BITS - count);
}

lh_bool_t
lh_bit_ops_test_u64(lh_uint64_t value, lh_uint32_t index)
{
    return LH_MATH_BIT_AND(value, lh_bit_ops_mask_u64(index)) != 0u;
}

lh_uint64_t
lh_bit_ops_set_u64(lh_uint64_t value, lh_uint32_t index)
{
    return LH_MATH_BIT_OR(value, lh_bit_ops_mask_u64(index));
}

lh_uint64_t
lh_bit_ops_clear_u64(lh_uint64_t value, lh_uint32_t index)
{
    return LH_MATH_BIT_AND(value, LH_MATH_BIT_NOT(lh_bit_ops_mask_u64(index)));
}

lh_uint64_t
lh_bit_ops_flip_u64(lh_uint64_t value, lh_uint32_t index)
{
    return LH_MATH_BIT_XOR(value, lh_bit_ops_mask_u64(index));
}
