/**
 * @file
 * @brief Native pointer-sized integer types and ABI checks.
 */
#ifndef LH_ADDR_TYPES_H
#define LH_ADDR_TYPES_H

#include "lh/compiler.h"
#include "lh/base/type.h"
#include "lh/addr/limits.h"
#include "lh/addr/width.h"

/**
 * @brief Unsigned integer capable of an object-pointer round trip.
 */
typedef LH_COMPILER_ABI_UINTPTR_TYPE lh_uintptr_t;

/**
 * @brief Signed integer capable of an object-pointer round trip.
 */
typedef LH_COMPILER_ABI_INTPTR_TYPE lh_intptr_t;

/**
 * @brief Compile-time unsigned address width and maximum check.
 */
typedef char lh_types_check_uintptr_t[(LH_BASE_TYPE_SIZE(lh_uintptr_t) == sizeof(void *) &&
                                       LH_BASE_TYPE_IS_UNSIGNED(lh_uintptr_t) &&
                                       LH_BASE_TYPE_NEG_ONE(lh_uintptr_t) == LH_UINTPTR_MAX)
                                          ? 1
                                          : -1];

/**
 * @brief Compile-time signed address width and range check.
 */
typedef char lh_types_check_intptr_t[(LH_BASE_TYPE_SIZE(lh_intptr_t) == sizeof(void *) &&
                                      LH_BASE_TYPE_IS_SIGNED(lh_intptr_t) &&
                                      (lh_intptr_t)LH_INTPTR_MAX == LH_INTPTR_MAX &&
                                      (lh_intptr_t)LH_INTPTR_MIN == LH_INTPTR_MIN)
                                         ? 1
                                         : -1];

#endif /* LH_ADDR_TYPES_H */
