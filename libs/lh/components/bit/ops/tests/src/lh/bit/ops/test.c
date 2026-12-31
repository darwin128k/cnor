/**
 * @file lh/bit/ops/test.c
 * @brief Exercise every bit position, invalid shifts and low-mask saturation.
 */
#include "lh/bit/ops.h"
#include "lh/numeric/fixed/limits.h"

/**
 * @brief Verify all 32-bit operations with an iterative reference.
 * @return Zero for success.
 */
static int
lh_bit_ops_verify_u32(void)
{
    lh_uint32_t expected = 1u;
    lh_uint32_t low = 0u;
    lh_uint32_t i;
    for (i = 0u; i < LH_INT32_BITS; ++i)
    {
        if (lh_bit_ops_mask_u32(i) != expected || lh_bit_ops_low_mask_u32(i) != low ||
            lh_bit_ops_set_u32(0u, i) != expected || !lh_bit_ops_test_u32(expected, i) ||
            lh_bit_ops_test_u32(0u, i) ||
            lh_bit_ops_clear_u32(LH_UINT32_MAX, i) != LH_UINT32_MAX - expected ||
            lh_bit_ops_flip_u32(expected, i) != 0u || lh_bit_ops_flip_u32(0u, i) != expected)
        {
            return 1;
        }
        low += expected;
        if (i + 1u < LH_INT32_BITS)
        {
            expected *= 2u;
        }
    }
    if (lh_bit_ops_mask_u32(LH_INT32_BITS) != 0u || lh_bit_ops_mask_u32(LH_UINT32_MAX) != 0u ||
        lh_bit_ops_test_u32(LH_UINT32_MAX, LH_INT32_BITS) ||
        lh_bit_ops_test_u32(LH_UINT32_MAX, LH_UINT32_MAX) ||
        lh_bit_ops_set_u32(0u, LH_INT32_BITS) != 0u ||
        lh_bit_ops_clear_u32(LH_UINT32_MAX, LH_UINT32_MAX) != LH_UINT32_MAX ||
        lh_bit_ops_flip_u32(LH_UINT32_MAX, LH_INT32_BITS) != LH_UINT32_MAX ||
        lh_bit_ops_low_mask_u32(LH_INT32_BITS) != LH_UINT32_MAX ||
        lh_bit_ops_low_mask_u32(LH_UINT32_MAX) != LH_UINT32_MAX)
    {
        return 2;
    }
    return 0;
}

/**
 * @brief Verify all 64-bit operations with an iterative reference.
 * @return Zero for success.
 */
static int
lh_bit_ops_verify_u64(void)
{
    lh_uint64_t expected = 1u;
    lh_uint64_t low = 0u;
    lh_uint32_t i;
    for (i = 0u; i < LH_INT64_BITS; ++i)
    {
        if (lh_bit_ops_mask_u64(i) != expected || lh_bit_ops_low_mask_u64(i) != low ||
            lh_bit_ops_set_u64(0u, i) != expected || !lh_bit_ops_test_u64(expected, i) ||
            lh_bit_ops_test_u64(0u, i) ||
            lh_bit_ops_clear_u64(LH_UINT64_MAX, i) != LH_UINT64_MAX - expected ||
            lh_bit_ops_flip_u64(expected, i) != 0u || lh_bit_ops_flip_u64(0u, i) != expected)
        {
            return 1;
        }
        low += expected;
        if (i + 1u < LH_INT64_BITS)
        {
            expected *= 2u;
        }
    }
    if (lh_bit_ops_mask_u64(LH_INT64_BITS) != 0u || lh_bit_ops_mask_u64(LH_UINT32_MAX) != 0u ||
        lh_bit_ops_test_u64(LH_UINT64_MAX, LH_INT64_BITS) ||
        lh_bit_ops_test_u64(LH_UINT64_MAX, LH_UINT32_MAX) ||
        lh_bit_ops_set_u64(0u, LH_INT64_BITS) != 0u ||
        lh_bit_ops_clear_u64(LH_UINT64_MAX, LH_UINT32_MAX) != LH_UINT64_MAX ||
        lh_bit_ops_flip_u64(LH_UINT64_MAX, LH_INT64_BITS) != LH_UINT64_MAX ||
        lh_bit_ops_low_mask_u64(LH_INT64_BITS) != LH_UINT64_MAX ||
        lh_bit_ops_low_mask_u64(LH_UINT32_MAX) != LH_UINT64_MAX)
    {
        return 2;
    }
    return 0;
}

/**
 * @brief Verify both unsigned word widths.
 * @return Zero for success.
 */
int
main(void)
{
    return lh_bit_ops_verify_u32() || lh_bit_ops_verify_u64();
}
