/**
 * @file lh/math/align.h
 * @brief Position of unsigned values relative to power-of-two boundaries.
 *
 * Tests, offsets and downward rounding cannot fail. Their alignment must be
 * a nonzero power of two, validated by the caller; other results are not
 * meaningful. Narrower unsigned operands widen without loss.
 * Upward rounding can overflow, so it validates its alignment and reports failure.
 */
#ifndef LH_MATH_ALIGN_H
#define LH_MATH_ALIGN_H

#include "lh/bool.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

/**
 * @brief Test whether a value lies exactly on an alignment boundary.
 * @param[in] value Address, offset or size.
 * @param[in] alignment Nonzero power of two in the same units.
 * @return True for a multiple of the alignment, including zero.
 */
lh_bool_t
lh_math_align_is_u64(lh_uint64_t value, lh_uint64_t alignment);

/**
 * @brief Measure the distance from the preceding alignment boundary.
 * @param[in] value Address, offset or size.
 * @param[in] alignment Nonzero power of two in the same units.
 * @return Distance strictly below the alignment, zero for an aligned value.
 */
lh_uint64_t
lh_math_align_offset_u64(lh_uint64_t value, lh_uint64_t alignment);

/**
 * @brief Round a value downward to an alignment boundary.
 * @param[in] value Address, offset or size.
 * @param[in] alignment Nonzero power of two in the same units.
 * @return Greatest multiple of the alignment not above the value.
 */
lh_uint64_t
lh_math_align_down_u64(lh_uint64_t value, lh_uint64_t alignment);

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

#endif /* LH_MATH_ALIGN_H */
