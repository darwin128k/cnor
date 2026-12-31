/**
 * @file
 * @brief Unsigned addition with overflow detection.
 */
#ifndef CNOR_MATH_ADD_H
#define CNOR_MATH_ADD_H

#include "lh/core/bool.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Add two unsigned 64-bit values with overflow detection.
 * @param[in] left First operand.
 * @param[in] right Second operand.
 * @param[out] result Writable sum, unchanged on failure.
 * @return true only when the sum is representable and result is not null.
 */
lh_bool_t
cnor_math_add_u64(lh_u64_t left, lh_u64_t right, lh_u64_t *result);

#endif /* CNOR_MATH_ADD_H */
