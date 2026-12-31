/**
 * @file
 * @brief Native forced-inline syntax for internal-linkage helpers.
 */
#ifndef LH_COMPILER_ATTRIBUTE_FORCE_INLINE_H
#define LH_COMPILER_ATTRIBUTE_FORCE_INLINE_H

#include "lh/compiler/attribute/builtin.h"

/**
 * @def LH_COMPILER_ATTRIBUTE_FORCE_INLINE
 * @brief Forced-inline declaration prefix for a static function.
 *
 * Defined only when the compiler supplies a forced-inline spelling.
 * This does not guarantee that every call can be inlined.
 */
#ifndef LH_COMPILER_ATTRIBUTE_FORCE_INLINE
#    ifdef LH_COMPILER_ATTRIBUTE_BUILTIN
#        define LH_COMPILER_ATTRIBUTE_FORCE_INLINE static LH_COMPILER_ATTRIBUTE_BUILTIN

#    endif /* LH_COMPILER_ATTRIBUTE_BUILTIN */

#endif /* LH_COMPILER_ATTRIBUTE_FORCE_INLINE */

#endif /* LH_COMPILER_ATTRIBUTE_FORCE_INLINE_H */
