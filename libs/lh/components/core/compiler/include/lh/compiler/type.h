/**
 * @file
 * @brief Identify the actual compiler independently of the target ABI.
 */
#ifndef LH_COMPILER_TYPE_H
#define LH_COMPILER_TYPE_H

/**
 * @def LH_COMPILER_TYPE_UNKNOWN
 * @brief Unrecognized compiler.
 */
#ifndef LH_COMPILER_TYPE_UNKNOWN
#    define LH_COMPILER_TYPE_UNKNOWN 0
#endif /* LH_COMPILER_TYPE_UNKNOWN */

/**
 * @def LH_COMPILER_TYPE_GCC
 * @brief GNU C compiler.
 */
#ifndef LH_COMPILER_TYPE_GCC
#    define LH_COMPILER_TYPE_GCC 1
#endif /* LH_COMPILER_TYPE_GCC */

/**
 * @def LH_COMPILER_TYPE_MSVC
 * @brief Microsoft C compiler.
 */
#ifndef LH_COMPILER_TYPE_MSVC
#    define LH_COMPILER_TYPE_MSVC 2
#endif /* LH_COMPILER_TYPE_MSVC */

/**
 * @def LH_COMPILER_TYPE_CLANG
 * @brief Clang compiler, including clang-cl.
 */
#ifndef LH_COMPILER_TYPE_CLANG
#    define LH_COMPILER_TYPE_CLANG 3
#endif /* LH_COMPILER_TYPE_CLANG */

/**
 * @def LH_COMPILER_TYPE
 * @brief Compiler family detected from predefined compiler macros.
 *
 * Detect Clang before MSVC and GCC because it may emulate either family.
 * This identifier describes syntax, not the target's integer or pointer ABI.
 */
#ifndef LH_COMPILER_TYPE
#    if defined(__clang__)
#        define LH_COMPILER_TYPE LH_COMPILER_TYPE_CLANG
#    elif defined(_MSC_VER)
#        define LH_COMPILER_TYPE LH_COMPILER_TYPE_MSVC
#    elif defined(__GNUC__)
#        define LH_COMPILER_TYPE LH_COMPILER_TYPE_GCC
#    else
#        define LH_COMPILER_TYPE LH_COMPILER_TYPE_UNKNOWN

#    endif /* defined(__clang__) */

#endif /* LH_COMPILER_TYPE */

/**
 * @def LH_COMPILER_TYPE_IS_GCC_LIKE
 * @brief Nonzero for GCC and Clang, which support GNU attribute syntax.
 */
#ifndef LH_COMPILER_TYPE_IS_GCC_LIKE
#    define LH_COMPILER_TYPE_IS_GCC_LIKE                                                           \
        ((LH_COMPILER_TYPE == LH_COMPILER_TYPE_GCC) || (LH_COMPILER_TYPE == LH_COMPILER_TYPE_CLANG))

#endif /* LH_COMPILER_TYPE_IS_GCC_LIKE */

#endif /* LH_COMPILER_TYPE_H */
