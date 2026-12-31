/**
 * @file lh/math/multiply.h
 * @brief Unsigned multiplication with overflow detection.
 */
#ifndef LH_MATH_MULTIPLY_H
#define LH_MATH_MULTIPLY_H

#include "lh/bool.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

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

#endif /* LH_MATH_MULTIPLY_H */
