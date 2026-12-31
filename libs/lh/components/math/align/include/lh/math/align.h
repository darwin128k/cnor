/**
 * @file lh/math/align.h
 * @brief Position of unsigned values relative to power-of-two boundaries.
 *
 * Every alignment must be a nonzero power of two, validated by the caller.
 * Results for any other alignment are not meaningful.
 * Narrower unsigned values and alignments widen without loss.
 * Checked upward rounding, which can overflow, belongs to lh/math.h.
 */
#ifndef LH_MATH_ALIGN_H
#define LH_MATH_ALIGN_H

#include "lh/bool.h"
#include "lh/numeric/fixed/types.h"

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

#endif /* LH_MATH_ALIGN_H */
