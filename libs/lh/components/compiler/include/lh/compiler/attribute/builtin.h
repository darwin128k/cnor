/**
 * @file
 * @brief Native forced-inline syntax without a storage-class policy.
 */
#ifndef LH_COMPILER_ATTRIBUTE_BUILTIN_H
#define LH_COMPILER_ATTRIBUTE_BUILTIN_H

#include "lh/compiler/type.h"

/**
 * @def LH_COMPILER_ATTRIBUTE_BUILTIN
 * @brief Forced-inline declaration prefix, without specifying linkage.
 *
 * Defined only when a native spelling is recognized.
 * The caller remains responsible for C inline linkage and definition rules.
 */
#ifndef LH_COMPILER_ATTRIBUTE_BUILTIN
#    if LH_COMPILER_TYPE_IS_GCC_LIKE
#        define LH_COMPILER_ATTRIBUTE_BUILTIN __attribute__((always_inline)) inline
#    elif LH_COMPILER_TYPE == LH_COMPILER_TYPE_MSVC
#        define LH_COMPILER_ATTRIBUTE_BUILTIN __forceinline

#    endif /* LH_COMPILER_TYPE_IS_GCC_LIKE */

#endif /* LH_COMPILER_ATTRIBUTE_BUILTIN */

#endif /* LH_COMPILER_ATTRIBUTE_BUILTIN_H */
