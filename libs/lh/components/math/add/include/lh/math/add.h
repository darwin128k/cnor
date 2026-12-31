/**
 * @file lh/math/add.h
 * @brief Unsigned addition with overflow detection.
 */
#ifndef LH_MATH_ADD_H
#define LH_MATH_ADD_H

#include "lh/bool.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Add two unsigned 64-bit values with overflow detection.
 * @param[in] left First operand.
 * @param[in] right Second operand.
 * @param[out] result Writable sum, unchanged on failure.
 * @return true only when the sum is representable and result is not null.
 */
lh_bool_t
lh_math_add_u64(lh_uint64_t left, lh_uint64_t right, lh_uint64_t *result);

#endif /* LH_MATH_ADD_H */
