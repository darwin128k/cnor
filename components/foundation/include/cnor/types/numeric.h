/**
 * @file
 * @brief CNOR exact-width signed and unsigned integers, limits and compile-time checks.
 */
#ifndef CNOR_TYPES_NUMERIC_H
#define CNOR_TYPES_NUMERIC_H

#include "cnor/types/compiler.h"

/**
 * @brief Required number of bits in a byte.
 */
#ifndef CNOR_CHAR_BITS
#    define CNOR_CHAR_BITS 8u

#endif /* CNOR_CHAR_BITS */

#if CNOR_CHAR_BITS != 8u
#    error "CNOR requires eight-bit bytes"

#endif /* CNOR_CHAR_BITS != 8u */

/**
 * @brief Compile-time requirement for an eight-bit unsigned character.
 */
typedef char cnor_types_check_octet_t[((unsigned char)-1 == 0xffu) ? 1 : -1];

/**
 * @brief Exact signed 8-bit integer.
 */
typedef CNOR_ABI_INT8_TYPE cnor_int8_t;

/**
 * @brief Exact unsigned 8-bit integer.
 */
typedef CNOR_ABI_UINT8_TYPE cnor_uint8_t;

/**
 * @brief Bit width of the 8-bit integer types.
 */
#ifndef CNOR_INT8_BITS
#    define CNOR_INT8_BITS 8u

#endif /* CNOR_INT8_BITS */

/**
 * @brief Largest signed 8-bit integer.
 */
#ifndef CNOR_INT8_MAX
#    define CNOR_INT8_MAX 127

#endif /* CNOR_INT8_MAX */

/**
 * @brief Smallest signed 8-bit integer.
 */
#ifndef CNOR_INT8_MIN
#    define CNOR_INT8_MIN (-CNOR_INT8_MAX - 1)

#endif /* CNOR_INT8_MIN */

/**
 * @brief Largest unsigned 8-bit integer.
 */
#ifndef CNOR_UINT8_MAX
#    define CNOR_UINT8_MAX 0xffu

#endif /* CNOR_UINT8_MAX */

#if CNOR_INT8_BITS != 8u || CNOR_INT8_MAX != 127 || CNOR_INT8_MIN != (-127 - 1) ||                 \
    CNOR_UINT8_MAX != 0xffu
#    error "CNOR exact-width integer limits must not change"

#endif /* CNOR 8-bit integer width and limits */

/**
 * @brief Compile-time signed 8-bit width and range check.
 */
typedef char
    cnor_types_check_int8_t[(sizeof(cnor_int8_t) * CNOR_CHAR_BITS == CNOR_INT8_BITS &&
                             (cnor_int8_t)-1 < 0 && (cnor_int8_t)CNOR_INT8_MAX == CNOR_INT8_MAX &&
                             (cnor_int8_t)CNOR_INT8_MIN == CNOR_INT8_MIN)
                                ? 1
                                : -1];

/**
 * @brief Compile-time unsigned 8-bit width and range check.
 */
typedef char cnor_types_check_uint8_t[(sizeof(cnor_uint8_t) * CNOR_CHAR_BITS == CNOR_INT8_BITS &&
                                       (cnor_uint8_t)-1 > 0 && (cnor_uint8_t)-1 == CNOR_UINT8_MAX)
                                          ? 1
                                          : -1];

/**
 * @brief Exact signed 16-bit integer.
 */
typedef CNOR_ABI_INT16_TYPE cnor_int16_t;

/**
 * @brief Exact unsigned 16-bit integer.
 */
typedef CNOR_ABI_UINT16_TYPE cnor_uint16_t;

/**
 * @brief Bit width of the 16-bit integer types.
 */
#ifndef CNOR_INT16_BITS
#    define CNOR_INT16_BITS 16u

#endif /* CNOR_INT16_BITS */

/**
 * @brief Largest signed 16-bit integer.
 */
#ifndef CNOR_INT16_MAX
#    define CNOR_INT16_MAX 32767

#endif /* CNOR_INT16_MAX */

/**
 * @brief Smallest signed 16-bit integer.
 */
#ifndef CNOR_INT16_MIN
#    define CNOR_INT16_MIN (-CNOR_INT16_MAX - 1)

#endif /* CNOR_INT16_MIN */

/**
 * @brief Largest unsigned 16-bit integer.
 */
#ifndef CNOR_UINT16_MAX
#    define CNOR_UINT16_MAX 0xffffu

#endif /* CNOR_UINT16_MAX */

#if CNOR_INT16_BITS != 16u || CNOR_INT16_MAX != 32767 || CNOR_INT16_MIN != (-32767 - 1) ||         \
    CNOR_UINT16_MAX != 0xffffu
#    error "CNOR exact-width integer limits must not change"

#endif /* CNOR 16-bit integer width and limits */

/**
 * @brief Compile-time signed 16-bit width and range check.
 */
typedef char cnor_types_check_int16_t[(sizeof(cnor_int16_t) * CNOR_CHAR_BITS == CNOR_INT16_BITS &&
                                       (cnor_int16_t)-1 < 0 &&
                                       (cnor_int16_t)CNOR_INT16_MAX == CNOR_INT16_MAX &&
                                       (cnor_int16_t)CNOR_INT16_MIN == CNOR_INT16_MIN)
                                          ? 1
                                          : -1];

/**
 * @brief Compile-time unsigned 16-bit width and range check.
 */
typedef char
    cnor_types_check_uint16_t[(sizeof(cnor_uint16_t) * CNOR_CHAR_BITS == CNOR_INT16_BITS &&
                               (cnor_uint16_t)-1 > 0 && (cnor_uint16_t)-1 == CNOR_UINT16_MAX)
                                  ? 1
                                  : -1];

/**
 * @brief Exact signed 32-bit integer.
 */
typedef CNOR_ABI_INT32_TYPE cnor_int32_t;

/**
 * @brief Exact unsigned 32-bit integer.
 */
typedef CNOR_ABI_UINT32_TYPE cnor_uint32_t;

/**
 * @brief Bit width of the 32-bit integer types.
 */
#ifndef CNOR_INT32_BITS
#    define CNOR_INT32_BITS 32u

#endif /* CNOR_INT32_BITS */

/**
 * @brief Largest signed 32-bit integer.
 */
#ifndef CNOR_INT32_MAX
#    define CNOR_INT32_MAX 2147483647

#endif /* CNOR_INT32_MAX */

/**
 * @brief Smallest signed 32-bit integer.
 */
#ifndef CNOR_INT32_MIN
#    define CNOR_INT32_MIN (-CNOR_INT32_MAX - 1)

#endif /* CNOR_INT32_MIN */

/**
 * @brief Largest unsigned 32-bit integer.
 */
#ifndef CNOR_UINT32_MAX
#    define CNOR_UINT32_MAX 0xffffffffu

#endif /* CNOR_UINT32_MAX */

#if CNOR_INT32_BITS != 32u || CNOR_INT32_MAX != 2147483647 ||                                      \
    CNOR_INT32_MIN != (-2147483647 - 1) || CNOR_UINT32_MAX != 0xffffffffu
#    error "CNOR exact-width integer limits must not change"

#endif /* CNOR 32-bit integer width and limits */

/**
 * @brief Compile-time signed 32-bit width and range check.
 */
typedef char cnor_types_check_int32_t[(sizeof(cnor_int32_t) * CNOR_CHAR_BITS == CNOR_INT32_BITS &&
                                       (cnor_int32_t)-1 < 0 &&
                                       (cnor_int32_t)CNOR_INT32_MAX == CNOR_INT32_MAX &&
                                       (cnor_int32_t)CNOR_INT32_MIN == CNOR_INT32_MIN)
                                          ? 1
                                          : -1];

/**
 * @brief Compile-time unsigned 32-bit width and range check.
 */
typedef char
    cnor_types_check_uint32_t[(sizeof(cnor_uint32_t) * CNOR_CHAR_BITS == CNOR_INT32_BITS &&
                               (cnor_uint32_t)-1 > 0 && (cnor_uint32_t)-1 == CNOR_UINT32_MAX)
                                  ? 1
                                  : -1];

/**
 * @brief Exact signed 64-bit integer.
 */
typedef CNOR_ABI_INT64_TYPE cnor_int64_t;

/**
 * @brief Exact unsigned 64-bit integer.
 */
typedef CNOR_ABI_UINT64_TYPE cnor_uint64_t;

/**
 * @brief Bit width of the 64-bit integer types.
 */
#ifndef CNOR_INT64_BITS
#    define CNOR_INT64_BITS 64u

#endif /* CNOR_INT64_BITS */

/**
 * @brief Largest signed 64-bit integer.
 */
#ifndef CNOR_INT64_MAX
#    define CNOR_INT64_MAX 9223372036854775807LL

#endif /* CNOR_INT64_MAX */

/**
 * @brief Smallest signed 64-bit integer.
 */
#ifndef CNOR_INT64_MIN
#    define CNOR_INT64_MIN (-CNOR_INT64_MAX - 1)

#endif /* CNOR_INT64_MIN */

/**
 * @brief Largest unsigned 64-bit integer.
 */
#ifndef CNOR_UINT64_MAX
#    define CNOR_UINT64_MAX 0xffffffffffffffffULL

#endif /* CNOR_UINT64_MAX */

#if CNOR_INT64_BITS != 64u || CNOR_INT64_MAX != 9223372036854775807LL ||                           \
    CNOR_INT64_MIN != (-9223372036854775807LL - 1) || CNOR_UINT64_MAX != 0xffffffffffffffffULL
#    error "CNOR exact-width integer limits must not change"

#endif /* CNOR 64-bit integer width and limits */

/**
 * @brief Compile-time signed 64-bit width and range check.
 */
typedef char cnor_types_check_int64_t[(sizeof(cnor_int64_t) * CNOR_CHAR_BITS == CNOR_INT64_BITS &&
                                       (cnor_int64_t)-1 < 0 &&
                                       (cnor_int64_t)CNOR_INT64_MAX == CNOR_INT64_MAX &&
                                       (cnor_int64_t)CNOR_INT64_MIN == CNOR_INT64_MIN)
                                          ? 1
                                          : -1];

/**
 * @brief Compile-time unsigned 64-bit width and range check.
 */
typedef char
    cnor_types_check_uint64_t[(sizeof(cnor_uint64_t) * CNOR_CHAR_BITS == CNOR_INT64_BITS &&
                               (cnor_uint64_t)-1 > 0 && (cnor_uint64_t)-1 == CNOR_UINT64_MAX)
                                  ? 1
                                  : -1];

/**
 * @brief Form an unsigned integer constant of at least 64 bits.
 * @param[in] value Unsuffixed nonnegative integer literal.
 */
#ifndef CNOR_UINT64_C
#    define CNOR_UINT64_C(value) value##ULL

#endif /* CNOR_UINT64_C */

#endif /* CNOR_TYPES_NUMERIC_H */
