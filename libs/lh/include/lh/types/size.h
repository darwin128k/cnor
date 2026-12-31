/**
 * @file
 * @brief LH native sizes and pointer differences.
 */
#ifndef LH_TYPES_SIZE_H
#define LH_TYPES_SIZE_H

#include "lh/types/compiler.h"

/**
 * @brief Native unsigned byte count and object size.
 */
typedef LH_ABI_SIZE_TYPE lh_size_t;

/**
 * @brief Native signed difference between pointers in the same array.
 */
typedef LH_ABI_PTRDIFF_TYPE lh_ptrdiff_t;

/**
 * @brief Largest native byte count.
 */
#ifndef LH_SIZE_MAX
#    define LH_SIZE_MAX LH_ABI_SIZE_MAX

#endif /* LH_SIZE_MAX */

/**
 * @brief Largest signed pointer difference.
 */
#ifndef LH_PTRDIFF_MAX
#    define LH_PTRDIFF_MAX LH_ABI_PTRDIFF_MAX

#endif /* LH_PTRDIFF_MAX */

/**
 * @brief Smallest signed pointer difference.
 */
#ifndef LH_PTRDIFF_MIN
#    define LH_PTRDIFF_MIN (-LH_PTRDIFF_MAX - 1)

#endif /* LH_PTRDIFF_MIN */

/**
 * @brief Compile-time native size width and maximum check.
 */
typedef char lh_types_check_size_t[(sizeof(lh_size_t) == sizeof(sizeof(0)) && (lh_size_t)-1 > 0 &&
                                    (lh_size_t)-1 == LH_SIZE_MAX)
                                       ? 1
                                       : -1];

/**
 * @brief Compile-time signed pointer difference width and range check.
 */
typedef char lh_types_check_ptrdiff_t[(sizeof(lh_ptrdiff_t) == sizeof((char *)0 - (char *)0) &&
                                       (lh_ptrdiff_t)-1 < 0 &&
                                       (lh_ptrdiff_t)LH_PTRDIFF_MAX == LH_PTRDIFF_MAX &&
                                       (lh_ptrdiff_t)LH_PTRDIFF_MIN == LH_PTRDIFF_MIN)
                                          ? 1
                                          : -1];

#endif /* LH_TYPES_SIZE_H */
