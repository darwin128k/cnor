/**
 * @file
 * @brief Checked unsigned arithmetic and extent validation.
 */
#ifndef LH_MATH_H
#define LH_MATH_H

#include "lh/types/boolean.h"
#include "lh/size/types.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Check a byte interval without overflowing its exclusive endpoint.
 * @param[in] extent Available byte count.
 * @param[in] offset Starting byte offset.
 * @param[in] size Requested byte count.
 * @return true when the entire interval is within extent.
 * Empty intervals at the end of the extent are valid.
 */
lh_bool_t
lh_math_range_size(lh_size_t extent, lh_size_t offset, lh_size_t size);

/**
 * @brief Check a 64-bit interval without overflowing its exclusive endpoint.
 * @param[in] extent Available units.
 * @param[in] offset Starting offset in the same units.
 * @param[in] size Requested unit count.
 * @return true when the entire interval is within extent.
 */
lh_bool_t
lh_math_range_u64(lh_uint64_t extent, lh_uint64_t offset, lh_uint64_t size);

/**
 * @brief Add two unsigned 64-bit values with overflow detection.
 * @param[in] left First operand.
 * @param[in] right Second operand.
 * @param[out] result Writable sum, unchanged on failure.
 * @return true only when the sum is representable and result is not null.
 */
lh_bool_t
lh_math_add_u64(lh_uint64_t left, lh_uint64_t right, lh_uint64_t *result);

/**
 * @brief Multiply two sizes without overflow.
 * @param[in] left First operand.
 * @param[in] right Second operand.
 * @param[out] result Writable product, unchanged on failure.
 * @return true only when the product is representable and result is not null.
 */
lh_bool_t
lh_math_multiply_size(lh_size_t left, lh_size_t right, lh_size_t *result);

/**
 * @brief Multiply two unsigned 64-bit values without overflow.
 * @param[in] left First operand.
 * @param[in] right Second operand.
 * @param[out] result Writable product, unchanged on failure.
 * @return true only when the product is representable and result is not null.
 *
 * A native size may be narrower than 64 bits, so byte offsets beyond the
 * native size range need this explicit 64-bit product.
 */
lh_bool_t
lh_math_multiply_u64(lh_uint64_t left, lh_uint64_t right, lh_uint64_t *result);

/**
 * @brief Round a 64-bit size upward to a power-of-two boundary.
 * @param[in] value Original size.
 * @param[in] alignment Nonzero power of two.
 * @param[out] result Writable aligned size, unchanged on failure.
 * @return true when the aligned result is representable.
 */
lh_bool_t
lh_math_align_up_u64(lh_uint64_t value, lh_uint64_t alignment, lh_uint64_t *result);

/**
 * @brief Round a size upward to a power-of-two boundary.
 * @param[in] value Original size.
 * @param[in] alignment Nonzero power of two.
 * @param[out] result Writable aligned size, unchanged on failure.
 * @return true when the aligned result is representable.
 */
lh_bool_t
lh_math_align_up_size(lh_size_t value, lh_size_t alignment, lh_size_t *result);

/**
 * @brief Find the exact binary shift of a nonzero power of two.
 * @param[in] value Candidate unsigned 32-bit value.
 * @param[out] shift Writable shift count, unchanged on failure.
 * @return true if value is a power of two and shift is not null.
 */
lh_bool_t
lh_math_pow2_shift_u32(lh_uint32_t value, lh_uint32_t *shift);

#endif /* LH_MATH_H */
