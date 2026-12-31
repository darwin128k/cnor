/**
 * @file
 * @brief Native thread-local storage declaration syntax.
 */
#ifndef LH_COMPILER_ATTRIBUTE_THREAD_LOCAL_H
#define LH_COMPILER_ATTRIBUTE_THREAD_LOCAL_H

#include "lh/compiler/type.h"

/**
 * @def LH_COMPILER_ATTRIBUTE_THREAD_LOCAL
 * @brief Native thread-local storage declaration prefix.
 *
 * Defined for recognized compiler spellings, not as a runtime capability.
 * Storage initialization and thread context support belong to the consumer.
 */
#ifndef LH_COMPILER_ATTRIBUTE_THREAD_LOCAL
#    if LH_COMPILER_TYPE_IS_GCC_LIKE
#        define LH_COMPILER_ATTRIBUTE_THREAD_LOCAL __thread
#    elif LH_COMPILER_TYPE == LH_COMPILER_TYPE_MSVC
#        define LH_COMPILER_ATTRIBUTE_THREAD_LOCAL __declspec(thread)

#    endif /* LH_COMPILER_TYPE_IS_GCC_LIKE */

#endif /* LH_COMPILER_ATTRIBUTE_THREAD_LOCAL */

#endif /* LH_COMPILER_ATTRIBUTE_THREAD_LOCAL_H */
