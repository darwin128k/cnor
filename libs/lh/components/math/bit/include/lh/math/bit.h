/**
 * @file lh/math/bit.h
 * @brief Native C99 integer bitwise primitives.
 *
 * These expressions preserve ordinary C integer promotions and conversions.
 * They evaluate each operand exactly once, without imposing a word width.
 * Use unsigned operands of sufficient rank for portable bit patterns.
 * Checked bit positions and word-width operations belong to lh/bit/ops.h.
 */
#ifndef LH_MATH_BIT_H
#define LH_MATH_BIT_H

/**
 * @def LH_MATH_BIT_AND(left, right)
 * @brief Bitwise conjunction.
 * @param[in] left First integer operand.
 * @param[in] right Second integer operand.
 * @return Result with the native C operator's type and semantics.
 */
#ifndef LH_MATH_BIT_AND
#    define LH_MATH_BIT_AND(left, right) ((left) & (right))

#endif /* LH_MATH_BIT_AND */

/**
 * @def LH_MATH_BIT_OR(left, right)
 * @brief Bitwise inclusive disjunction.
 * @param[in] left First integer operand.
 * @param[in] right Second integer operand.
 * @return Result with the native C operator's type and semantics.
 */
#ifndef LH_MATH_BIT_OR
#    define LH_MATH_BIT_OR(left, right) ((left) | (right))

#endif /* LH_MATH_BIT_OR */

/**
 * @def LH_MATH_BIT_XOR(left, right)
 * @brief Bitwise exclusive disjunction.
 * @param[in] left First integer operand.
 * @param[in] right Second integer operand.
 * @return Result with the native C operator's type and semantics.
 */
#ifndef LH_MATH_BIT_XOR
#    define LH_MATH_BIT_XOR(left, right) ((left) ^ (right))

#endif /* LH_MATH_BIT_XOR */

/**
 * @def LH_MATH_BIT_NOT(value)
 * @brief Bitwise complement.
 * @param[in] value Integer operand.
 * @return Result with the native C operator's type and semantics.
 */
#ifndef LH_MATH_BIT_NOT
#    define LH_MATH_BIT_NOT(value) (~(value))

#endif /* LH_MATH_BIT_NOT */

/**
 * @def LH_MATH_BIT_SHL(value, count)
 * @brief Native left shift.
 * @param[in] value Integer operand. Use an unsigned type for portable shifts.
 * @param[in] count Nonnegative count below the width of the promoted left operand.
 * Signed operands must also satisfy the C99 left-shift representability rules.
 * @return Result with the native C operator's type and semantics.
 */
#ifndef LH_MATH_BIT_SHL
#    define LH_MATH_BIT_SHL(value, count) ((value) << (count))

#endif /* LH_MATH_BIT_SHL */

/**
 * @def LH_MATH_BIT_SHR(value, count)
 * @brief Native right shift.
 * @param[in] value Integer operand. Use an unsigned type for portable shifts.
 * @param[in] count Nonnegative count below the width of the promoted left operand.
 * Right shift of a negative signed operand is implementation-defined.
 * @return Result with the native C operator's type and semantics.
 */
#ifndef LH_MATH_BIT_SHR
#    define LH_MATH_BIT_SHR(value, count) ((value) >> (count))

#endif /* LH_MATH_BIT_SHR */

#endif /* LH_MATH_BIT_H */
