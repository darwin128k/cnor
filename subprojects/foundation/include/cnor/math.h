/**
 * @file
 * @brief Checked unsigned arithmetic and extent validation.
 */
#ifndef CNOR_MATH_H
#define CNOR_MATH_H

#include "cnor/types/boolean.h"
#include "cnor/types/size.h"
#include "cnor/types/numeric.h"

/**
 * @brief Check a byte interval without overflowing its exclusive endpoint.
 * @param[in] extent Available byte count.
 * @param[in] offset Starting byte offset.
 * @param[in] size Requested byte count.
 * @return true when the entire interval is within extent.
 * Empty intervals at the end of the extent are valid.
 */
cnor_bool_t
cnor_math_range_size(cnor_size_t extent, cnor_size_t offset, cnor_size_t size);

/**
 * @brief Check a 64-bit interval without overflowing its exclusive endpoint.
 * @param[in] extent Available units.
 * @param[in] offset Starting offset in the same units.
 * @param[in] size Requested unit count.
 * @return true when the entire interval is within extent.
 */
cnor_bool_t
cnor_math_range_u64(cnor_uint64_t extent, cnor_uint64_t offset, cnor_uint64_t size);

/**
 * @brief Add two unsigned 64-bit values with overflow detection.
 * @param[in] left First operand.
 * @param[in] right Second operand.
 * @param[out] result Writable sum, unchanged on failure.
 * @return true only when the sum is representable and result is not null.
 */
cnor_bool_t
cnor_math_add_u64(cnor_uint64_t left, cnor_uint64_t right, cnor_uint64_t *result);

/**
 * @brief Multiply two sizes without overflow.
 * @param[in] left First operand.
 * @param[in] right Second operand.
 * @param[out] result Writable product, unchanged on failure.
 * @return true only when the product is representable and result is not null.
 */
cnor_bool_t
cnor_math_multiply_size(cnor_size_t left, cnor_size_t right, cnor_size_t *result);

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
cnor_bool_t
cnor_math_multiply_u64(cnor_uint64_t left, cnor_uint64_t right, cnor_uint64_t *result);

/**
 * @brief Round a 64-bit size upward to a power-of-two boundary.
 * @param[in] value Original size.
 * @param[in] alignment Nonzero power of two.
 * @param[out] result Writable aligned size, unchanged on failure.
 * @return true when the aligned result is representable.
 */
cnor_bool_t
cnor_math_align_up_u64(cnor_uint64_t value, cnor_uint64_t alignment, cnor_uint64_t *result);

/**
 * @brief Round a size upward to a power-of-two boundary.
 * @param[in] value Original size.
 * @param[in] alignment Nonzero power of two.
 * @param[out] result Writable aligned size, unchanged on failure.
 * @return true when the aligned result is representable.
 */
cnor_bool_t
cnor_math_align_up_size(cnor_size_t value, cnor_size_t alignment, cnor_size_t *result);

/**
 * @brief Find the exact binary shift of a nonzero power of two.
 * @param[in] value Candidate unsigned 32-bit value.
 * @param[out] shift Writable shift count, unchanged on failure.
 * @return true if value is a power of two and shift is not null.
 */
cnor_bool_t
cnor_math_pow2_shift_u32(cnor_uint32_t value, cnor_uint32_t *shift);

#endif /* CNOR_MATH_H */
