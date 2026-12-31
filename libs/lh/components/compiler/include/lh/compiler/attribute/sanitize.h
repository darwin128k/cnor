/**
 * @file
 * @brief Native address sanitizer annotation where supported.
 */
#ifndef LH_COMPILER_ATTRIBUTE_SANITIZE_H
#define LH_COMPILER_ATTRIBUTE_SANITIZE_H

#include "lh/compiler/type.h"

/**
 * @def LH_COMPILER_ATTRIBUTE_NO_SANITIZE_ADDRESS
 * @brief Declaration prefix disabling address sanitizer instrumentation.
 *
 * Defined only when the active compiler exposes a supported spelling.
 * Its availability does not imply a sanitizer runtime is present.
 */
#ifndef LH_COMPILER_ATTRIBUTE_NO_SANITIZE_ADDRESS
#    if LH_COMPILER_TYPE_IS_GCC_LIKE && defined(__has_attribute)
#        if __has_attribute(no_sanitize_address)
#            define LH_COMPILER_ATTRIBUTE_NO_SANITIZE_ADDRESS __attribute__((no_sanitize_address))

#        endif /* __has_attribute(no_sanitize_address) */

#    elif LH_COMPILER_TYPE == LH_COMPILER_TYPE_MSVC && defined(__SANITIZE_ADDRESS__)
#        define LH_COMPILER_ATTRIBUTE_NO_SANITIZE_ADDRESS __declspec(no_sanitize_address)

#    endif /* LH_COMPILER_TYPE_IS_GCC_LIKE && defined(__has_attribute) */

#endif /* LH_COMPILER_ATTRIBUTE_NO_SANITIZE_ADDRESS */

#endif /* LH_COMPILER_ATTRIBUTE_SANITIZE_H */
