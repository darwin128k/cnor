/**
 * @file
 * @brief Native pointer-sized integer limits.
 */
#ifndef LH_ADDR_LIMITS_H
#define LH_ADDR_LIMITS_H

#include "lh/compiler.h"

/**
 * @brief Largest unsigned pointer-sized integer.
 */
#ifndef LH_UINTPTR_MAX
#    define LH_UINTPTR_MAX LH_COMPILER_ABI_UINTPTR_MAX
#endif /* LH_UINTPTR_MAX */

/**
 * @brief Largest signed pointer-sized integer.
 */
#ifndef LH_INTPTR_MAX
#    define LH_INTPTR_MAX LH_COMPILER_ABI_INTPTR_MAX
#endif /* LH_INTPTR_MAX */

/**
 * @brief Smallest signed pointer-sized integer.
 */
#ifndef LH_INTPTR_MIN
#    define LH_INTPTR_MIN (-LH_INTPTR_MAX - 1)
#endif /* LH_INTPTR_MIN */

#endif /* LH_ADDR_LIMITS_H */
