/**
 * @file
 * @brief Compiler ABI adapter for the Microsoft Windows data model.
 */
#ifndef CNOR_TYPES_COMPILER_MSVC_H
#define CNOR_TYPES_COMPILER_MSVC_H
#if !defined(_MSC_VER) || !defined(_WIN32)
#    error "CNOR Microsoft ABI adapter requires the Microsoft Windows C ABI"
#endif

/**
 * @brief Signed 8-bit ABI type.
 */
#ifndef CNOR_ABI_INT8_TYPE
#    define CNOR_ABI_INT8_TYPE signed char
#endif

/**
 * @brief Unsigned 8-bit ABI type.
 */
#ifndef CNOR_ABI_UINT8_TYPE
#    define CNOR_ABI_UINT8_TYPE unsigned char
#endif

/**
 * @brief Signed 16-bit ABI type.
 */
#ifndef CNOR_ABI_INT16_TYPE
#    define CNOR_ABI_INT16_TYPE signed short
#endif

/**
 * @brief Unsigned 16-bit ABI type.
 */
#ifndef CNOR_ABI_UINT16_TYPE
#    define CNOR_ABI_UINT16_TYPE unsigned short
#endif

/**
 * @brief Signed 32-bit ABI type.
 */
#ifndef CNOR_ABI_INT32_TYPE
#    define CNOR_ABI_INT32_TYPE signed int
#endif

/**
 * @brief Unsigned 32-bit ABI type.
 */
#ifndef CNOR_ABI_UINT32_TYPE
#    define CNOR_ABI_UINT32_TYPE unsigned int
#endif

/**
 * @brief Signed 64-bit ABI type.
 */
#ifndef CNOR_ABI_INT64_TYPE
#    define CNOR_ABI_INT64_TYPE signed long long
#endif

/**
 * @brief Unsigned 64-bit ABI type.
 */
#ifndef CNOR_ABI_UINT64_TYPE
#    define CNOR_ABI_UINT64_TYPE unsigned long long
#endif

/**
 * @brief Microsoft ABI pointer-width integer base type.
 */
#ifndef CNOR_ABI_MSVC_WORD
#    ifdef _WIN64
#        define CNOR_ABI_MSVC_WORD long long
#    else
#        define CNOR_ABI_MSVC_WORD int
#    endif
#endif
/**
 * @brief Microsoft ABI maximum signed native integer.
 */
#ifndef CNOR_ABI_MSVC_SIGNED_MAX
#    ifdef _WIN64
#        define CNOR_ABI_MSVC_SIGNED_MAX 0x7fffffffffffffffLL
#    else
#        define CNOR_ABI_MSVC_SIGNED_MAX 0x7fffffff
#    endif
#endif
/**
 * @brief Microsoft ABI maximum unsigned native integer.
 */
#ifndef CNOR_ABI_MSVC_UNSIGNED_MAX
#    ifdef _WIN64
#        define CNOR_ABI_MSVC_UNSIGNED_MAX 0xffffffffffffffffULL
#    else
#        define CNOR_ABI_MSVC_UNSIGNED_MAX 0xffffffffu
#    endif
#endif
/**
 * @brief Native object size ABI type.
 */
#ifndef CNOR_ABI_SIZE_TYPE
#    define CNOR_ABI_SIZE_TYPE unsigned CNOR_ABI_MSVC_WORD
#endif

/**
 * @brief Native signed pointer difference ABI type.
 */
#ifndef CNOR_ABI_PTRDIFF_TYPE
#    define CNOR_ABI_PTRDIFF_TYPE signed CNOR_ABI_MSVC_WORD
#endif

/**
 * @brief Signed pointer-sized integer ABI type.
 */
#ifndef CNOR_ABI_INTPTR_TYPE
#    define CNOR_ABI_INTPTR_TYPE signed CNOR_ABI_MSVC_WORD
#endif

/**
 * @brief Unsigned pointer-sized integer ABI type.
 */
#ifndef CNOR_ABI_UINTPTR_TYPE
#    define CNOR_ABI_UINTPTR_TYPE unsigned CNOR_ABI_MSVC_WORD
#endif

/**
 * @brief Maximum native object size.
 */
#ifndef CNOR_ABI_SIZE_MAX
#    define CNOR_ABI_SIZE_MAX CNOR_ABI_MSVC_UNSIGNED_MAX
#endif

/**
 * @brief Maximum signed pointer difference.
 */
#ifndef CNOR_ABI_PTRDIFF_MAX
#    define CNOR_ABI_PTRDIFF_MAX CNOR_ABI_MSVC_SIGNED_MAX
#endif

/**
 * @brief Maximum signed pointer-sized integer.
 */
#ifndef CNOR_ABI_INTPTR_MAX
#    define CNOR_ABI_INTPTR_MAX CNOR_ABI_MSVC_SIGNED_MAX
#endif

/**
 * @brief Maximum unsigned pointer-sized integer.
 */
#ifndef CNOR_ABI_UINTPTR_MAX
#    define CNOR_ABI_UINTPTR_MAX CNOR_ABI_MSVC_UNSIGNED_MAX
#endif

#endif
