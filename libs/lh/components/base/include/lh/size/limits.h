/**
 * @file
 * @brief Native size and pointer-difference limits.
 */
#ifndef LH_SIZE_LIMITS_H
#define LH_SIZE_LIMITS_H

#include "lh/compiler.h"

/**
 * @brief Largest native byte count.
 */
#ifndef LH_SIZE_MAX
#    define LH_SIZE_MAX LH_COMPILER_ABI_SIZE_MAX
#endif /* LH_SIZE_MAX */

/**
 * @brief Largest signed pointer difference.
 */
#ifndef LH_PTRDIFF_MAX
#    define LH_PTRDIFF_MAX LH_COMPILER_ABI_PTRDIFF_MAX
#endif /* LH_PTRDIFF_MAX */

/**
 * @brief Smallest signed pointer difference.
 */
#ifndef LH_PTRDIFF_MIN
#    define LH_PTRDIFF_MIN (-LH_PTRDIFF_MAX - 1)
#endif /* LH_PTRDIFF_MIN */

#endif /* LH_SIZE_LIMITS_H */
