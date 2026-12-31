/**
 * @file lh/bit/ops.h
 * @brief Checked unsigned word masks and individual bit operations.
 *
 * Positions are zero-based, from the least significant bit.
 * Invalid positions never cause an out-of-range shift.
 */
#ifndef LH_BIT_OPS_H
#define LH_BIT_OPS_H

#include "lh/bool.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Produce a mask for one bit in a 32-bit word.
 * @param[in] index Zero-based bit position.
 * @return A one-bit mask, or zero when index is outside the word.
 */
lh_uint32_t
lh_bit_ops_mask_u32(lh_uint32_t index);

/**
 * @brief Produce a mask of the least significant bits in a 32-bit word.
 * @param[in] count Number of low bits requested.
 * @return Zero for zero count; all bits set for a count at least the word width.
 */
lh_uint32_t
lh_bit_ops_low_mask_u32(lh_uint32_t count);

/**
 * @brief Test an individual bit in a 32-bit word.
 * @param[in] value Original unsigned word.
 * @param[in] index Zero-based bit position.
 * @return True only if the requested bit exists and is set.
 */
lh_bool_t
lh_bit_ops_test_u32(lh_uint32_t value, lh_uint32_t index);

/**
 * @brief Set an individual bit in a 32-bit word.
 * @param[in] value Original unsigned word.
 * @param[in] index Zero-based bit position.
 * @return Updated value, unchanged for an invalid index.
 */
lh_uint32_t
lh_bit_ops_set_u32(lh_uint32_t value, lh_uint32_t index);

/**
 * @brief Clear an individual bit in a 32-bit word.
 * @param[in] value Original unsigned word.
 * @param[in] index Zero-based bit position.
 * @return Updated value, unchanged for an invalid index.
 */
lh_uint32_t
lh_bit_ops_clear_u32(lh_uint32_t value, lh_uint32_t index);

/**
 * @brief Toggle an individual bit in a 32-bit word.
 * @param[in] value Original unsigned word.
 * @param[in] index Zero-based bit position.
 * @return Updated value, unchanged for an invalid index.
 */
lh_uint32_t
lh_bit_ops_flip_u32(lh_uint32_t value, lh_uint32_t index);

/**
 * @brief Produce a mask for one bit in a 64-bit word.
 * @param[in] index Zero-based bit position.
 * @return A one-bit mask, or zero when index is outside the word.
 */
lh_uint64_t
lh_bit_ops_mask_u64(lh_uint32_t index);

/**
 * @brief Produce a mask of the least significant bits in a 64-bit word.
 * @param[in] count Number of low bits requested.
 * @return Zero for zero count; all bits set for a count at least the word width.
 */
lh_uint64_t
lh_bit_ops_low_mask_u64(lh_uint32_t count);

/**
 * @brief Test an individual bit in a 64-bit word.
 * @param[in] value Original unsigned word.
 * @param[in] index Zero-based bit position.
 * @return True only if the requested bit exists and is set.
 */
lh_bool_t
lh_bit_ops_test_u64(lh_uint64_t value, lh_uint32_t index);

/**
 * @brief Set an individual bit in a 64-bit word.
 * @param[in] value Original unsigned word.
 * @param[in] index Zero-based bit position.
 * @return Updated value, unchanged for an invalid index.
 */
lh_uint64_t
lh_bit_ops_set_u64(lh_uint64_t value, lh_uint32_t index);

/**
 * @brief Clear an individual bit in a 64-bit word.
 * @param[in] value Original unsigned word.
 * @param[in] index Zero-based bit position.
 * @return Updated value, unchanged for an invalid index.
 */
lh_uint64_t
lh_bit_ops_clear_u64(lh_uint64_t value, lh_uint32_t index);

/**
 * @brief Toggle an individual bit in a 64-bit word.
 * @param[in] value Original unsigned word.
 * @param[in] index Zero-based bit position.
 * @return Updated value, unchanged for an invalid index.
 */
lh_uint64_t
lh_bit_ops_flip_u64(lh_uint64_t value, lh_uint32_t index);

#endif /* LH_BIT_OPS_H */
