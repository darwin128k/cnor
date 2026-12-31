/**
 * @file
 * @brief Native size and pointer-difference types and ABI checks.
 */
#ifndef LH_SIZE_TYPES_H
#define LH_SIZE_TYPES_H

#include "lh/compiler.h"
#include "lh/base/type.h"
#include "lh/size/limits.h"

/**
 * @brief Native unsigned byte count and object size.
 */
typedef LH_COMPILER_ABI_SIZE_TYPE lh_size_t;

/**
 * @brief Native signed difference between pointers in the same array.
 */
typedef LH_COMPILER_ABI_PTRDIFF_TYPE lh_ptrdiff_t;

/**
 * @brief Compile-time native size width and maximum check.
 */
typedef char lh_types_check_size_t[(LH_BASE_TYPE_SIZE(lh_size_t) == sizeof(sizeof(0)) &&
                                    LH_BASE_TYPE_IS_UNSIGNED(lh_size_t) &&
                                    LH_BASE_TYPE_NEG_ONE(lh_size_t) == LH_SIZE_MAX)
                                       ? 1
                                       : -1];

/**
 * @brief Compile-time signed pointer difference width and range check.
 */
typedef char
    lh_types_check_ptrdiff_t[(LH_BASE_TYPE_SIZE(lh_ptrdiff_t) == sizeof((char *)0 - (char *)0) &&
                              LH_BASE_TYPE_IS_SIGNED(lh_ptrdiff_t) &&
                              (lh_ptrdiff_t)LH_PTRDIFF_MAX == LH_PTRDIFF_MAX &&
                              (lh_ptrdiff_t)LH_PTRDIFF_MIN == LH_PTRDIFF_MIN)
                                 ? 1
                                 : -1];

#endif /* LH_SIZE_TYPES_H */
