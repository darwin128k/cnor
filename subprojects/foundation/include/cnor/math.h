/**
 * @file
 * @brief Checked unsigned arithmetic and extent validation.
 */
#ifndef CNOR_MATH_H
#define CNOR_MATH_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Check a byte interval without overflowing its exclusive endpoint.
 * @param[in] extent Available byte count.
 * @param[in] offset Starting byte offset.
 * @param[in] size Requested byte count.
 * @return true when the entire interval is within extent.
 * Empty intervals at the end of the extent are valid.
 */
bool
cnor_math_range_size(size_t extent, size_t offset, size_t size);

/**
 * @brief Check a 64-bit interval without overflowing its exclusive endpoint.
 * @param[in] extent Available units.
 * @param[in] offset Starting offset in the same units.
 * @param[in] size Requested unit count.
 * @return true when the entire interval is within extent.
 */
bool
cnor_math_range_u64(uint64_t extent, uint64_t offset, uint64_t size);

/**
 * @brief Add two unsigned 64-bit values with overflow detection.
 * @param[in] left First operand.
 * @param[in] right Second operand.
 * @param[out] result Writable sum, unchanged on failure.
 * @return true only when the sum is representable and result is not null.
 */
bool
cnor_math_add_u64(uint64_t left, uint64_t right, uint64_t *result);

/**
 * @brief Multiply two sizes without overflow.
 * @param[in] left First operand.
 * @param[in] right Second operand.
 * @param[out] result Writable product, unchanged on failure.
 * @return true only when the product is representable and result is not null.
 */
bool
cnor_math_multiply_size(size_t left, size_t right, size_t *result);

/**
 * @brief Round a size upward to a power-of-two boundary.
 * @param[in] value Original size.
 * @param[in] alignment Nonzero power of two.
 * @param[out] result Writable aligned size, unchanged on failure.
 * @return true when the aligned result is representable.
 */
bool
cnor_math_align_up_size(size_t value, size_t alignment, size_t *result);

/**
 * @brief Find the exact binary shift of a nonzero power of two.
 * @param[in] value Candidate unsigned 32-bit value.
 * @param[out] shift Writable shift count, unchanged on failure.
 * @return true if value is a power of two and shift is not null.
 */
bool
cnor_math_pow2_shift_u32(uint32_t value, uint32_t *shift);
#endif
