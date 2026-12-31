/**
 * @file
 * @brief Overflow-free validation of extents and intervals.
 */
#ifndef CNOR_MATH_RANGE_H
#define CNOR_MATH_RANGE_H

#include "lh/core/bool.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Check a byte interval without overflowing its exclusive endpoint.
 * @param[in] extent Available byte count.
 * @param[in] offset Starting byte offset.
 * @param[in] size Requested byte count.
 * @return true when the entire interval is within extent.
 * Empty intervals at the end of the extent are valid.
 */
lh_bool_t
cnor_math_range_size(lh_usize_t extent, lh_usize_t offset, lh_usize_t size);

/**
 * @brief Check a 64-bit interval without overflowing its exclusive endpoint.
 * @param[in] extent Available units.
 * @param[in] offset Starting offset in the same units.
 * @param[in] size Requested unit count.
 * @return true when the entire interval is within extent.
 */
lh_bool_t
cnor_math_range_u64(lh_u64_t extent, lh_u64_t offset, lh_u64_t size);

#endif /* CNOR_MATH_RANGE_H */
