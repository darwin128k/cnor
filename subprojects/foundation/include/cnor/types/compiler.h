/**
 * @file
 * @brief Select an explicit compiler ABI without including a standard library header.
 */
#ifndef CNOR_TYPES_COMPILER_H
#define CNOR_TYPES_COMPILER_H

/**
 * @brief Optional build-provided header containing the CNOR_ABI type and limit macros.
 * The header must describe the compiler's actual integer, size and address ABI.
 * Do not substitute equally sized but incompatible native C types.
 */
#ifndef CNOR_TYPES_ABI_HEADER
#    if defined(__INT8_TYPE__) && defined(__UINT8_TYPE__) && defined(__INT16_TYPE__) &&            \
        defined(__UINT16_TYPE__) && defined(__INT32_TYPE__) && defined(__UINT32_TYPE__) &&         \
        defined(__INT64_TYPE__) && defined(__UINT64_TYPE__) && defined(__SIZE_TYPE__) &&           \
        defined(__PTRDIFF_TYPE__) && defined(__INTPTR_TYPE__) && defined(__UINTPTR_TYPE__) &&      \
        defined(__SIZE_MAX__) && defined(__PTRDIFF_MAX__) && defined(__INTPTR_MAX__) &&            \
        defined(__UINTPTR_MAX__)
#        define CNOR_TYPES_ABI_HEADER "cnor/types/compiler/builtin.h"
#    elif defined(_MSC_VER) && defined(_WIN32)
#        define CNOR_TYPES_ABI_HEADER "cnor/types/compiler/msvc.h"
#    else
#        error "CNOR needs an explicit compiler ABI adapter"

#    endif /* Built-in compiler ABI macros */

#endif /* CNOR_TYPES_ABI_HEADER */
#include CNOR_TYPES_ABI_HEADER

#endif /* CNOR_TYPES_COMPILER_H */
