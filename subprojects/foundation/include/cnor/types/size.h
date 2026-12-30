/**
 * @file
 * @brief CNOR native sizes and pointer differences.
 */
#ifndef CNOR_TYPES_SIZE_H
#define CNOR_TYPES_SIZE_H

#include "cnor/types/compiler.h"

/**
 * @brief Native unsigned byte count and object size.
 */
typedef CNOR_ABI_SIZE_TYPE cnor_size_t;

/**
 * @brief Native signed difference between pointers in the same array.
 */
typedef CNOR_ABI_PTRDIFF_TYPE cnor_ptrdiff_t;

/**
 * @brief Largest native byte count.
 */
#ifndef CNOR_SIZE_MAX
#    define CNOR_SIZE_MAX CNOR_ABI_SIZE_MAX

#endif /* CNOR_SIZE_MAX */

/**
 * @brief Largest signed pointer difference.
 */
#ifndef CNOR_PTRDIFF_MAX
#    define CNOR_PTRDIFF_MAX CNOR_ABI_PTRDIFF_MAX

#endif /* CNOR_PTRDIFF_MAX */

/**
 * @brief Smallest signed pointer difference.
 */
#ifndef CNOR_PTRDIFF_MIN
#    define CNOR_PTRDIFF_MIN (-CNOR_PTRDIFF_MAX - 1)

#endif /* CNOR_PTRDIFF_MIN */

/**
 * @brief Compile-time native size width and maximum check.
 */
typedef char cnor_types_check_size_t[(sizeof(cnor_size_t) == sizeof(sizeof(0)) &&
                                      (cnor_size_t)-1 > 0 && (cnor_size_t)-1 == CNOR_SIZE_MAX)
                                         ? 1
                                         : -1];

/**
 * @brief Compile-time signed pointer difference width and range check.
 */
typedef char cnor_types_check_ptrdiff_t[(sizeof(cnor_ptrdiff_t) == sizeof((char *)0 - (char *)0) &&
                                         (cnor_ptrdiff_t)-1 < 0 &&
                                         (cnor_ptrdiff_t)CNOR_PTRDIFF_MAX == CNOR_PTRDIFF_MAX &&
                                         (cnor_ptrdiff_t)CNOR_PTRDIFF_MIN == CNOR_PTRDIFF_MIN)
                                            ? 1
                                            : -1];

#endif /* CNOR_TYPES_SIZE_H */
