/**
 * @file lh/math/range.h
 * @brief Overflow-free validation of extents and intervals.
 */
#ifndef LH_MATH_RANGE_H
#define LH_MATH_RANGE_H

#include "lh/bool.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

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

#endif /* LH_MATH_RANGE_H */
