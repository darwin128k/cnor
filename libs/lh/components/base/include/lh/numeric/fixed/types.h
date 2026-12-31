/**
 * @file
 * @brief Exact-width integer types and ABI checks.
 */
#ifndef LH_NUMERIC_FIXED_TYPES_H
#define LH_NUMERIC_FIXED_TYPES_H

#include "lh/compiler.h"
#include "lh/numeric/fixed/limits.h"

/**
 * @brief Compile-time requirement for an eight-bit unsigned character.
 */
typedef char lh_types_check_octet_t[((unsigned char)-1 == 0xffu) ? 1 : -1];

/**
 * @brief Exact signed 8-bit integer.
 */
typedef LH_COMPILER_ABI_INT8_TYPE lh_int8_t;

/**
 * @brief Exact unsigned 8-bit integer.
 */
typedef LH_COMPILER_ABI_UINT8_TYPE lh_uint8_t;

/**
 * @brief Compile-time signed 8-bit width and range check.
 */
typedef char lh_types_check_int8_t[(sizeof(lh_int8_t) * LH_CHAR_BITS == LH_INT8_BITS &&
                                    (lh_int8_t)-1 < 0 && (lh_int8_t)LH_INT8_MAX == LH_INT8_MAX &&
                                    (lh_int8_t)LH_INT8_MIN == LH_INT8_MIN)
                                       ? 1
                                       : -1];

/**
 * @brief Compile-time unsigned 8-bit width and range check.
 */
typedef char lh_types_check_uint8_t[(sizeof(lh_uint8_t) * LH_CHAR_BITS == LH_INT8_BITS &&
                                     (lh_uint8_t)-1 > 0 && (lh_uint8_t)-1 == LH_UINT8_MAX)
                                        ? 1
                                        : -1];

/**
 * @brief Exact signed 16-bit integer.
 */
typedef LH_COMPILER_ABI_INT16_TYPE lh_int16_t;

/**
 * @brief Exact unsigned 16-bit integer.
 */
typedef LH_COMPILER_ABI_UINT16_TYPE lh_uint16_t;

/**
 * @brief Compile-time signed 16-bit width and range check.
 */
typedef char
    lh_types_check_int16_t[(sizeof(lh_int16_t) * LH_CHAR_BITS == LH_INT16_BITS &&
                            (lh_int16_t)-1 < 0 && (lh_int16_t)LH_INT16_MAX == LH_INT16_MAX &&
                            (lh_int16_t)LH_INT16_MIN == LH_INT16_MIN)
                               ? 1
                               : -1];

/**
 * @brief Compile-time unsigned 16-bit width and range check.
 */
typedef char lh_types_check_uint16_t[(sizeof(lh_uint16_t) * LH_CHAR_BITS == LH_INT16_BITS &&
                                      (lh_uint16_t)-1 > 0 && (lh_uint16_t)-1 == LH_UINT16_MAX)
                                         ? 1
                                         : -1];

/**
 * @brief Exact signed 32-bit integer.
 */
typedef LH_COMPILER_ABI_INT32_TYPE lh_int32_t;

/**
 * @brief Exact unsigned 32-bit integer.
 */
typedef LH_COMPILER_ABI_UINT32_TYPE lh_uint32_t;

/**
 * @brief Compile-time signed 32-bit width and range check.
 */
typedef char
    lh_types_check_int32_t[(sizeof(lh_int32_t) * LH_CHAR_BITS == LH_INT32_BITS &&
                            (lh_int32_t)-1 < 0 && (lh_int32_t)LH_INT32_MAX == LH_INT32_MAX &&
                            (lh_int32_t)LH_INT32_MIN == LH_INT32_MIN)
                               ? 1
                               : -1];

/**
 * @brief Compile-time unsigned 32-bit width and range check.
 */
typedef char lh_types_check_uint32_t[(sizeof(lh_uint32_t) * LH_CHAR_BITS == LH_INT32_BITS &&
                                      (lh_uint32_t)-1 > 0 && (lh_uint32_t)-1 == LH_UINT32_MAX)
                                         ? 1
                                         : -1];

/**
 * @brief Exact signed 64-bit integer.
 */
typedef LH_COMPILER_ABI_INT64_TYPE lh_int64_t;

/**
 * @brief Exact unsigned 64-bit integer.
 */
typedef LH_COMPILER_ABI_UINT64_TYPE lh_uint64_t;

/**
 * @brief Compile-time signed 64-bit width and range check.
 */
typedef char
    lh_types_check_int64_t[(sizeof(lh_int64_t) * LH_CHAR_BITS == LH_INT64_BITS &&
                            (lh_int64_t)-1 < 0 && (lh_int64_t)LH_INT64_MAX == LH_INT64_MAX &&
                            (lh_int64_t)LH_INT64_MIN == LH_INT64_MIN)
                               ? 1
                               : -1];

/**
 * @brief Compile-time unsigned 64-bit width and range check.
 */
typedef char lh_types_check_uint64_t[(sizeof(lh_uint64_t) * LH_CHAR_BITS == LH_INT64_BITS &&
                                      (lh_uint64_t)-1 > 0 && (lh_uint64_t)-1 == LH_UINT64_MAX)
                                         ? 1
                                         : -1];

#endif /* LH_NUMERIC_FIXED_TYPES_H */
