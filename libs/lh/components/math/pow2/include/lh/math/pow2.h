/**
 * @file lh/math/pow2.h
 * @brief Positive power-of-two predicates for portable unsigned types.
 */
#ifndef LH_MATH_POW2_H
#define LH_MATH_POW2_H

#include "lh/bool.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

/**
 * @brief Test whether an unsigned value is a positive power of two.
 * @param[in] value Candidate value.
 * @return True for exactly one set bit, including one; false for zero.
 */
lh_bool_t
lh_math_pow2_is_u32(lh_uint32_t value);

/**
 * @brief Test whether an unsigned value is a positive power of two.
 * @param[in] value Candidate value.
 * @return True for exactly one set bit, including one; false for zero.
 */
lh_bool_t
lh_math_pow2_is_u64(lh_uint64_t value);

/**
 * @brief Test whether an unsigned value is a positive power of two.
 * @param[in] value Candidate value.
 * @return True for exactly one set bit, including one; false for zero.
 */
lh_bool_t
lh_math_pow2_is_size(lh_size_t value);

#endif /* LH_MATH_POW2_H */
