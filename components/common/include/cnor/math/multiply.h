/**
 * @file
 * @brief Unsigned multiplication with overflow detection.
 */
#ifndef CNOR_MATH_MULTIPLY_H
#define CNOR_MATH_MULTIPLY_H

#include "lh/core/bool.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Multiply two sizes without overflow.
 * @param[in] left First operand.
 * @param[in] right Second operand.
 * @param[out] result Writable product, unchanged on failure.
 * @return true only when the product is representable and result is not null.
 */
lh_bool_t
cnor_math_multiply_size(lh_usize_t left, lh_usize_t right, lh_usize_t *result);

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
cnor_math_multiply_u64(lh_u64_t left, lh_u64_t right, lh_u64_t *result);

#endif /* CNOR_MATH_MULTIPLY_H */
