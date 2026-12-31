/**
 * @file
 * @brief Compiler ABI adapter for the Microsoft Windows data model.
 */
#ifndef LH_COMPILER_MSVC_H
#define LH_COMPILER_MSVC_H

#if !defined(_MSC_VER) || !defined(_WIN32)
#    error "LH Microsoft ABI adapter requires the Microsoft Windows C ABI"

#endif /* !defined(_MSC_VER) || !defined(_WIN32) */

/**
 * @def LH_COMPILER_ABI_INT8_TYPE
 * @brief Signed 8-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_INT8_TYPE
#    define LH_COMPILER_ABI_INT8_TYPE signed char
#endif /* LH_COMPILER_ABI_INT8_TYPE */

/**
 * @def LH_COMPILER_ABI_UINT8_TYPE
 * @brief Unsigned 8-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_UINT8_TYPE
#    define LH_COMPILER_ABI_UINT8_TYPE unsigned char
#endif /* LH_COMPILER_ABI_UINT8_TYPE */

/**
 * @def LH_COMPILER_ABI_INT16_TYPE
 * @brief Signed 16-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_INT16_TYPE
#    define LH_COMPILER_ABI_INT16_TYPE signed short
#endif /* LH_COMPILER_ABI_INT16_TYPE */

/**
 * @def LH_COMPILER_ABI_UINT16_TYPE
 * @brief Unsigned 16-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_UINT16_TYPE
#    define LH_COMPILER_ABI_UINT16_TYPE unsigned short
#endif /* LH_COMPILER_ABI_UINT16_TYPE */

/**
 * @def LH_COMPILER_ABI_INT32_TYPE
 * @brief Signed 32-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_INT32_TYPE
#    define LH_COMPILER_ABI_INT32_TYPE signed int
#endif /* LH_COMPILER_ABI_INT32_TYPE */

/**
 * @def LH_COMPILER_ABI_UINT32_TYPE
 * @brief Unsigned 32-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_UINT32_TYPE
#    define LH_COMPILER_ABI_UINT32_TYPE unsigned int
#endif /* LH_COMPILER_ABI_UINT32_TYPE */

/**
 * @def LH_COMPILER_ABI_INT64_TYPE
 * @brief Signed 64-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_INT64_TYPE
#    define LH_COMPILER_ABI_INT64_TYPE signed long long
#endif /* LH_COMPILER_ABI_INT64_TYPE */

/**
 * @def LH_COMPILER_ABI_UINT64_TYPE
 * @brief Unsigned 64-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_UINT64_TYPE
#    define LH_COMPILER_ABI_UINT64_TYPE unsigned long long
#endif /* LH_COMPILER_ABI_UINT64_TYPE */

/**
 * @def LH_COMPILER_ABI_MSVC_WORD
 * @brief Microsoft ABI pointer-width integer base type.
 */
#ifndef LH_COMPILER_ABI_MSVC_WORD
#    ifdef _WIN64
#        define LH_COMPILER_ABI_MSVC_WORD long long
#    else
#        define LH_COMPILER_ABI_MSVC_WORD int

#    endif /* _WIN64 */

#endif /* LH_COMPILER_ABI_MSVC_WORD */
/**
 * @def LH_COMPILER_ABI_MSVC_SIGNED_MAX
 * @brief Microsoft ABI maximum signed native integer.
 */
#ifndef LH_COMPILER_ABI_MSVC_SIGNED_MAX
#    ifdef _WIN64
#        define LH_COMPILER_ABI_MSVC_SIGNED_MAX 0x7fffffffffffffffLL
#    else
#        define LH_COMPILER_ABI_MSVC_SIGNED_MAX 0x7fffffff

#    endif /* _WIN64 */

#endif /* LH_COMPILER_ABI_MSVC_SIGNED_MAX */
/**
 * @def LH_COMPILER_ABI_MSVC_UNSIGNED_MAX
 * @brief Microsoft ABI maximum unsigned native integer.
 */
#ifndef LH_COMPILER_ABI_MSVC_UNSIGNED_MAX
#    ifdef _WIN64
#        define LH_COMPILER_ABI_MSVC_UNSIGNED_MAX 0xffffffffffffffffULL
#    else
#        define LH_COMPILER_ABI_MSVC_UNSIGNED_MAX 0xffffffffu

#    endif /* _WIN64 */

#endif /* LH_COMPILER_ABI_MSVC_UNSIGNED_MAX */
/**
 * @def LH_COMPILER_ABI_SIZE_TYPE
 * @brief Native object size ABI type.
 */
#ifndef LH_COMPILER_ABI_SIZE_TYPE
#    define LH_COMPILER_ABI_SIZE_TYPE unsigned LH_COMPILER_ABI_MSVC_WORD
#endif /* LH_COMPILER_ABI_SIZE_TYPE */

/**
 * @def LH_COMPILER_ABI_PTRDIFF_TYPE
 * @brief Native signed pointer difference ABI type.
 */
#ifndef LH_COMPILER_ABI_PTRDIFF_TYPE
#    define LH_COMPILER_ABI_PTRDIFF_TYPE signed LH_COMPILER_ABI_MSVC_WORD
#endif /* LH_COMPILER_ABI_PTRDIFF_TYPE */

/**
 * @def LH_COMPILER_ABI_INTPTR_TYPE
 * @brief Signed pointer-sized integer ABI type.
 */
#ifndef LH_COMPILER_ABI_INTPTR_TYPE
#    define LH_COMPILER_ABI_INTPTR_TYPE signed LH_COMPILER_ABI_MSVC_WORD
#endif /* LH_COMPILER_ABI_INTPTR_TYPE */

/**
 * @def LH_COMPILER_ABI_UINTPTR_TYPE
 * @brief Unsigned pointer-sized integer ABI type.
 */
#ifndef LH_COMPILER_ABI_UINTPTR_TYPE
#    define LH_COMPILER_ABI_UINTPTR_TYPE unsigned LH_COMPILER_ABI_MSVC_WORD
#endif /* LH_COMPILER_ABI_UINTPTR_TYPE */

/**
 * @def LH_COMPILER_ABI_SIZE_MAX
 * @brief Maximum native object size.
 */
#ifndef LH_COMPILER_ABI_SIZE_MAX
#    define LH_COMPILER_ABI_SIZE_MAX LH_COMPILER_ABI_MSVC_UNSIGNED_MAX
#endif /* LH_COMPILER_ABI_SIZE_MAX */

/**
 * @def LH_COMPILER_ABI_PTRDIFF_MAX
 * @brief Maximum signed pointer difference.
 */
#ifndef LH_COMPILER_ABI_PTRDIFF_MAX
#    define LH_COMPILER_ABI_PTRDIFF_MAX LH_COMPILER_ABI_MSVC_SIGNED_MAX
#endif /* LH_COMPILER_ABI_PTRDIFF_MAX */

/**
 * @def LH_COMPILER_ABI_INTPTR_MAX
 * @brief Maximum signed pointer-sized integer.
 */
#ifndef LH_COMPILER_ABI_INTPTR_MAX
#    define LH_COMPILER_ABI_INTPTR_MAX LH_COMPILER_ABI_MSVC_SIGNED_MAX
#endif /* LH_COMPILER_ABI_INTPTR_MAX */

/**
 * @def LH_COMPILER_ABI_UINTPTR_MAX
 * @brief Maximum unsigned pointer-sized integer.
 */
#ifndef LH_COMPILER_ABI_UINTPTR_MAX
#    define LH_COMPILER_ABI_UINTPTR_MAX LH_COMPILER_ABI_MSVC_UNSIGNED_MAX
#endif /* LH_COMPILER_ABI_UINTPTR_MAX */

#endif /* LH_COMPILER_MSVC_H */
