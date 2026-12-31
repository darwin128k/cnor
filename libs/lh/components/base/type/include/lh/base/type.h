/**
 * @file lh/base/type.h
 * @brief Compile-time type properties and typed integer values.
 */
#ifndef LH_BASE_TYPE_H
#define LH_BASE_TYPE_H

#include "lh/compiler/byte.h"

/**
 * @def LH_BASE_TYPE_SIZE(type)
 * @brief Size of a complete object type in native C bytes.
 * @param[in] type Complete object type.
 * @return Size with the native result type of sizeof.
 *
 * Fixed-size types yield an integer constant expression.
 * Variable length array types can require runtime evaluation.
 */
#ifndef LH_BASE_TYPE_SIZE
#    define LH_BASE_TYPE_SIZE(type) sizeof(type)

#endif /* LH_BASE_TYPE_SIZE */

/**
 * @def LH_BASE_TYPE_BITS(type)
 * @brief Object representation width, including any padding bits.
 * @param[in] type Complete object type.
 * @return Number of bits in its complete object representation.
 */
#ifndef LH_BASE_TYPE_BITS
#    define LH_BASE_TYPE_BITS(type) (LH_BASE_TYPE_SIZE(type) * LH_COMPILER_BYTE_BITS)

#endif /* LH_BASE_TYPE_BITS */

/**
 * @def LH_BASE_TYPE_CAST(type, expr)
 * @brief Convert an expression to the requested C type.
 * @param[in] type Target scalar type.
 * @param[in] expr Expression to convert, evaluated once.
 * @return Converted value with ordinary C conversion semantics.
 */
#ifndef LH_BASE_TYPE_CAST
#    define LH_BASE_TYPE_CAST(type, expr) ((type)(expr))

#endif /* LH_BASE_TYPE_CAST */

/**
 * @def LH_BASE_TYPE_ZERO(type)
 * @brief Typed zero, or a null pointer for a pointer type.
 * @param[in] type Scalar type.
 * @return Zero converted to the given type.
 */
#ifndef LH_BASE_TYPE_ZERO
#    define LH_BASE_TYPE_ZERO(type) LH_BASE_TYPE_CAST(type, 0)

#endif /* LH_BASE_TYPE_ZERO */

/**
 * @def LH_BASE_TYPE_ONE(type)
 * @brief Typed numeric one.
 * @param[in] type Arithmetic type.
 * @return One converted to the given type.
 */
#ifndef LH_BASE_TYPE_ONE
#    define LH_BASE_TYPE_ONE(type) LH_BASE_TYPE_CAST(type, 1)

#endif /* LH_BASE_TYPE_ONE */

/**
 * @def LH_BASE_TYPE_NEG_ONE(type)
 * @brief Typed numeric negative one.
 * @param[in] type Arithmetic type.
 * @return Negative one converted to the given type.
 *
 * Unsigned integer types receive their maximum representable value.
 */
#ifndef LH_BASE_TYPE_NEG_ONE
#    define LH_BASE_TYPE_NEG_ONE(type) LH_BASE_TYPE_CAST(type, -1)

#endif /* LH_BASE_TYPE_NEG_ONE */

/**
 * @def LH_BASE_TYPE_IS_SIGNED(type)
 * @brief Test whether an integer type can represent negative one.
 * @param[in] type Integer type.
 * @return Nonzero for a signed integer type, zero otherwise.
 */
#ifndef LH_BASE_TYPE_IS_SIGNED
#    define LH_BASE_TYPE_IS_SIGNED(type) (!(LH_BASE_TYPE_NEG_ONE(type) > LH_BASE_TYPE_ZERO(type)))

#endif /* LH_BASE_TYPE_IS_SIGNED */

/**
 * @def LH_BASE_TYPE_IS_UNSIGNED(type)
 * @brief Test whether an integer type is unsigned.
 * @param[in] type Integer type.
 * @return Nonzero for an unsigned integer type, zero otherwise.
 */
#ifndef LH_BASE_TYPE_IS_UNSIGNED
#    define LH_BASE_TYPE_IS_UNSIGNED(type) (!LH_BASE_TYPE_IS_SIGNED(type))

#endif /* LH_BASE_TYPE_IS_UNSIGNED */

/**
 * @def LH_BASE_TYPE_MSB_POS(type)
 * @brief Index of the most significant representation bit.
 * @param[in] type Non-Boolean integer type without padding bits.
 * @return Zero-based index of its highest representation bit.
 */
#ifndef LH_BASE_TYPE_MSB_POS
#    define LH_BASE_TYPE_MSB_POS(type) (LH_BASE_TYPE_BITS(type) - 1u)

#endif /* LH_BASE_TYPE_MSB_POS */

/**
 * @def LH_BASE_TYPE_MSB(type)
 * @brief Integer value with only its highest representation bit set.
 * @param[in] type Non-Boolean, padding-free integer type of at least two bits.
 * @return Highest-bit value for unsigned types, minimum for signed two's-complement types.
 *
 * Signed types require two's-complement representation.
 * Shift by one less than the sign-bit index, then negate and double,
 * avoiding the undefined signed left shift into the sign bit.
 * The result is an integer constant expression for fixed integer types.
 */
#ifndef LH_BASE_TYPE_MSB
#    define LH_BASE_TYPE_MSB(type)                                                                 \
        LH_BASE_TYPE_CAST(type,                                                                    \
                          -((LH_BASE_TYPE_ONE(type)) << (LH_BASE_TYPE_MSB_POS(type) - 1u)) * 2)

#endif /* LH_BASE_TYPE_MSB */

#endif /* LH_BASE_TYPE_H */
