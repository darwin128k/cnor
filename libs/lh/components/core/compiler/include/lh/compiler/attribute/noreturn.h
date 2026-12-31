/**
 * @file
 * @brief Native syntax for a function that never returns.
 */
#ifndef LH_COMPILER_ATTRIBUTE_NORETURN_H
#define LH_COMPILER_ATTRIBUTE_NORETURN_H

#include "lh/compiler/type.h"

/**
 * @def LH_COMPILER_ATTRIBUTE_NORETURN
 * @brief Declaration prefix for a function that never returns to its caller.
 *
 * Defined only when a native spelling is recognized.
 * This annotation does not implement termination.
 */
#ifndef LH_COMPILER_ATTRIBUTE_NORETURN
#    if LH_COMPILER_TYPE_IS_GCC_LIKE
#        define LH_COMPILER_ATTRIBUTE_NORETURN __attribute__((noreturn))
#    elif LH_COMPILER_TYPE == LH_COMPILER_TYPE_MSVC
#        define LH_COMPILER_ATTRIBUTE_NORETURN __declspec(noreturn)

#    endif /* LH_COMPILER_TYPE_IS_GCC_LIKE */

#endif /* LH_COMPILER_ATTRIBUTE_NORETURN */

#endif /* LH_COMPILER_ATTRIBUTE_NORETURN_H */
