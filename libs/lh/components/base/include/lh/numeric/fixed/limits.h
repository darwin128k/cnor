/**
 * @file
 * @brief Exact-width integer limits and constant construction.
 */
#ifndef LH_NUMERIC_FIXED_LIMITS_H
#define LH_NUMERIC_FIXED_LIMITS_H

#include "lh/compiler/byte.h"

/**
 * @def LH_CHAR_BITS
 * @brief Required number of bits in a byte.
 */
#ifndef LH_CHAR_BITS
#    define LH_CHAR_BITS LH_COMPILER_BYTE_BITS
#endif /* LH_CHAR_BITS */

#if LH_CHAR_BITS != 8u || LH_CHAR_BITS != LH_COMPILER_BYTE_BITS
#    error "LH requires eight-bit bytes"

#endif /* LH_CHAR_BITS != 8u || LH_CHAR_BITS != LH_COMPILER_BYTE_BITS */

/**
 * @brief Bit width of the 8-bit integer types.
 */
#ifndef LH_INT8_BITS
#    define LH_INT8_BITS 8u
#endif /* LH_INT8_BITS */

/**
 * @brief Largest signed 8-bit integer.
 */
#ifndef LH_INT8_MAX
#    define LH_INT8_MAX 127
#endif /* LH_INT8_MAX */

/**
 * @brief Smallest signed 8-bit integer.
 */
#ifndef LH_INT8_MIN
#    define LH_INT8_MIN (-LH_INT8_MAX - 1)
#endif /* LH_INT8_MIN */

/**
 * @brief Largest unsigned 8-bit integer.
 */
#ifndef LH_UINT8_MAX
#    define LH_UINT8_MAX 0xffu
#endif /* LH_UINT8_MAX */

#if LH_INT8_BITS != 8u || LH_INT8_MAX != 127 || LH_INT8_MIN != (-127 - 1) || LH_UINT8_MAX != 0xffu
#    error "LH exact-width integer limits must not change"

#endif /* LH_INT8_BITS != 8u || LH_INT8_MAX != 127 || LH_INT8_MIN != (-127 - 1) || LH_UINT8_MAX != 0xffu */

/**
 * @brief Bit width of the 16-bit integer types.
 */
#ifndef LH_INT16_BITS
#    define LH_INT16_BITS 16u
#endif /* LH_INT16_BITS */

/**
 * @brief Largest signed 16-bit integer.
 */
#ifndef LH_INT16_MAX
#    define LH_INT16_MAX 32767
#endif /* LH_INT16_MAX */

/**
 * @brief Smallest signed 16-bit integer.
 */
#ifndef LH_INT16_MIN
#    define LH_INT16_MIN (-LH_INT16_MAX - 1)
#endif /* LH_INT16_MIN */

/**
 * @brief Largest unsigned 16-bit integer.
 */
#ifndef LH_UINT16_MAX
#    define LH_UINT16_MAX 0xffffu
#endif /* LH_UINT16_MAX */

#if LH_INT16_BITS != 16u || LH_INT16_MAX != 32767 || LH_INT16_MIN != (-32767 - 1) ||               \
    LH_UINT16_MAX != 0xffffu
#    error "LH exact-width integer limits must not change"

#endif /* LH 16-bit integer width and limits */

/**
 * @brief Bit width of the 32-bit integer types.
 */
#ifndef LH_INT32_BITS
#    define LH_INT32_BITS 32u
#endif /* LH_INT32_BITS */

/**
 * @brief Largest signed 32-bit integer.
 */
#ifndef LH_INT32_MAX
#    define LH_INT32_MAX 2147483647
#endif /* LH_INT32_MAX */

/**
 * @brief Smallest signed 32-bit integer.
 */
#ifndef LH_INT32_MIN
#    define LH_INT32_MIN (-LH_INT32_MAX - 1)
#endif /* LH_INT32_MIN */

/**
 * @brief Largest unsigned 32-bit integer.
 */
#ifndef LH_UINT32_MAX
#    define LH_UINT32_MAX 0xffffffffu
#endif /* LH_UINT32_MAX */

#if LH_INT32_BITS != 32u || LH_INT32_MAX != 2147483647 || LH_INT32_MIN != (-2147483647 - 1) ||     \
    LH_UINT32_MAX != 0xffffffffu
#    error "LH exact-width integer limits must not change"

#endif /* LH 32-bit integer width and limits */

/**
 * @brief Bit width of the 64-bit integer types.
 */
#ifndef LH_INT64_BITS
#    define LH_INT64_BITS 64u
#endif /* LH_INT64_BITS */

/**
 * @brief Largest signed 64-bit integer.
 */
#ifndef LH_INT64_MAX
#    define LH_INT64_MAX 9223372036854775807LL
#endif /* LH_INT64_MAX */

/**
 * @brief Smallest signed 64-bit integer.
 */
#ifndef LH_INT64_MIN
#    define LH_INT64_MIN (-LH_INT64_MAX - 1)
#endif /* LH_INT64_MIN */

/**
 * @brief Largest unsigned 64-bit integer.
 */
#ifndef LH_UINT64_MAX
#    define LH_UINT64_MAX 0xffffffffffffffffULL
#endif /* LH_UINT64_MAX */

#if LH_INT64_BITS != 64u || LH_INT64_MAX != 9223372036854775807LL ||                               \
    LH_INT64_MIN != (-9223372036854775807LL - 1) || LH_UINT64_MAX != 0xffffffffffffffffULL
#    error "LH exact-width integer limits must not change"

#endif /* LH 64-bit integer width and limits */

/**
 * @brief Form an unsigned integer constant of at least 64 bits.
 * @param[in] value Unsuffixed nonnegative integer literal.
 */
#ifndef LH_UINT64_C
#    define LH_UINT64_C(value) value##ULL

#endif /* LH_UINT64_C */

#endif /* LH_NUMERIC_FIXED_LIMITS_H */
