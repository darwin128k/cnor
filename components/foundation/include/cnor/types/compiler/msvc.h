/**
 * @file
 * @brief Compiler ABI adapter for the Microsoft Windows data model.
 */
#ifndef CNOR_TYPES_COMPILER_MSVC_H
#define CNOR_TYPES_COMPILER_MSVC_H

#if !defined(_MSC_VER) || !defined(_WIN32)
#    error "CNOR Microsoft ABI adapter requires the Microsoft Windows C ABI"

#endif /* !defined(_MSC_VER) || !defined(_WIN32) */

/**
 * @brief Signed 8-bit ABI type.
 */
#ifndef CNOR_ABI_INT8_TYPE
#    define CNOR_ABI_INT8_TYPE signed char

#endif /* CNOR_ABI_INT8_TYPE */

/**
 * @brief Unsigned 8-bit ABI type.
 */
#ifndef CNOR_ABI_UINT8_TYPE
#    define CNOR_ABI_UINT8_TYPE unsigned char

#endif /* CNOR_ABI_UINT8_TYPE */

/**
 * @brief Signed 16-bit ABI type.
 */
#ifndef CNOR_ABI_INT16_TYPE
#    define CNOR_ABI_INT16_TYPE signed short

#endif /* CNOR_ABI_INT16_TYPE */

/**
 * @brief Unsigned 16-bit ABI type.
 */
#ifndef CNOR_ABI_UINT16_TYPE
#    define CNOR_ABI_UINT16_TYPE unsigned short

#endif /* CNOR_ABI_UINT16_TYPE */

/**
 * @brief Signed 32-bit ABI type.
 */
#ifndef CNOR_ABI_INT32_TYPE
#    define CNOR_ABI_INT32_TYPE signed int

#endif /* CNOR_ABI_INT32_TYPE */

/**
 * @brief Unsigned 32-bit ABI type.
 */
#ifndef CNOR_ABI_UINT32_TYPE
#    define CNOR_ABI_UINT32_TYPE unsigned int

#endif /* CNOR_ABI_UINT32_TYPE */

/**
 * @brief Signed 64-bit ABI type.
 */
#ifndef CNOR_ABI_INT64_TYPE
#    define CNOR_ABI_INT64_TYPE signed long long

#endif /* CNOR_ABI_INT64_TYPE */

/**
 * @brief Unsigned 64-bit ABI type.
 */
#ifndef CNOR_ABI_UINT64_TYPE
#    define CNOR_ABI_UINT64_TYPE unsigned long long

#endif /* CNOR_ABI_UINT64_TYPE */

/**
 * @brief Microsoft ABI pointer-width integer base type.
 */
#ifndef CNOR_ABI_MSVC_WORD
#    ifdef _WIN64
#        define CNOR_ABI_MSVC_WORD long long
#    else
#        define CNOR_ABI_MSVC_WORD int

#    endif /* _WIN64 */

#endif /* CNOR_ABI_MSVC_WORD */
/**
 * @brief Microsoft ABI maximum signed native integer.
 */
#ifndef CNOR_ABI_MSVC_SIGNED_MAX
#    ifdef _WIN64
#        define CNOR_ABI_MSVC_SIGNED_MAX 0x7fffffffffffffffLL
#    else
#        define CNOR_ABI_MSVC_SIGNED_MAX 0x7fffffff

#    endif /* _WIN64 */

#endif /* CNOR_ABI_MSVC_SIGNED_MAX */
/**
 * @brief Microsoft ABI maximum unsigned native integer.
 */
#ifndef CNOR_ABI_MSVC_UNSIGNED_MAX
#    ifdef _WIN64
#        define CNOR_ABI_MSVC_UNSIGNED_MAX 0xffffffffffffffffULL
#    else
#        define CNOR_ABI_MSVC_UNSIGNED_MAX 0xffffffffu

#    endif /* _WIN64 */

#endif /* CNOR_ABI_MSVC_UNSIGNED_MAX */
/**
 * @brief Native object size ABI type.
 */
#ifndef CNOR_ABI_SIZE_TYPE
#    define CNOR_ABI_SIZE_TYPE unsigned CNOR_ABI_MSVC_WORD

#endif /* CNOR_ABI_SIZE_TYPE */

/**
 * @brief Native signed pointer difference ABI type.
 */
#ifndef CNOR_ABI_PTRDIFF_TYPE
#    define CNOR_ABI_PTRDIFF_TYPE signed CNOR_ABI_MSVC_WORD

#endif /* CNOR_ABI_PTRDIFF_TYPE */

/**
 * @brief Signed pointer-sized integer ABI type.
 */
#ifndef CNOR_ABI_INTPTR_TYPE
#    define CNOR_ABI_INTPTR_TYPE signed CNOR_ABI_MSVC_WORD

#endif /* CNOR_ABI_INTPTR_TYPE */

/**
 * @brief Unsigned pointer-sized integer ABI type.
 */
#ifndef CNOR_ABI_UINTPTR_TYPE
#    define CNOR_ABI_UINTPTR_TYPE unsigned CNOR_ABI_MSVC_WORD

#endif /* CNOR_ABI_UINTPTR_TYPE */

/**
 * @brief Maximum native object size.
 */
#ifndef CNOR_ABI_SIZE_MAX
#    define CNOR_ABI_SIZE_MAX CNOR_ABI_MSVC_UNSIGNED_MAX

#endif /* CNOR_ABI_SIZE_MAX */

/**
 * @brief Maximum signed pointer difference.
 */
#ifndef CNOR_ABI_PTRDIFF_MAX
#    define CNOR_ABI_PTRDIFF_MAX CNOR_ABI_MSVC_SIGNED_MAX

#endif /* CNOR_ABI_PTRDIFF_MAX */

/**
 * @brief Maximum signed pointer-sized integer.
 */
#ifndef CNOR_ABI_INTPTR_MAX
#    define CNOR_ABI_INTPTR_MAX CNOR_ABI_MSVC_SIGNED_MAX

#endif /* CNOR_ABI_INTPTR_MAX */

/**
 * @brief Maximum unsigned pointer-sized integer.
 */
#ifndef CNOR_ABI_UINTPTR_MAX
#    define CNOR_ABI_UINTPTR_MAX CNOR_ABI_MSVC_UNSIGNED_MAX

#endif /* CNOR_ABI_UINTPTR_MAX */

#endif /* CNOR_TYPES_COMPILER_MSVC_H */
