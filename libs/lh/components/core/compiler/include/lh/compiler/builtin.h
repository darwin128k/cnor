/**
 * @file
 * @brief Compiler ABI adapter using target-specific predefined integer types.
 */
#ifndef LH_COMPILER_BUILTIN_H
#define LH_COMPILER_BUILTIN_H

/**
 * @def LH_COMPILER_ABI_INT8_TYPE
 * @brief Signed 8-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_INT8_TYPE
#    define LH_COMPILER_ABI_INT8_TYPE __INT8_TYPE__
#endif /* LH_COMPILER_ABI_INT8_TYPE */

/**
 * @def LH_COMPILER_ABI_UINT8_TYPE
 * @brief Unsigned 8-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_UINT8_TYPE
#    define LH_COMPILER_ABI_UINT8_TYPE __UINT8_TYPE__
#endif /* LH_COMPILER_ABI_UINT8_TYPE */

/**
 * @def LH_COMPILER_ABI_INT16_TYPE
 * @brief Signed 16-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_INT16_TYPE
#    define LH_COMPILER_ABI_INT16_TYPE __INT16_TYPE__
#endif /* LH_COMPILER_ABI_INT16_TYPE */

/**
 * @def LH_COMPILER_ABI_UINT16_TYPE
 * @brief Unsigned 16-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_UINT16_TYPE
#    define LH_COMPILER_ABI_UINT16_TYPE __UINT16_TYPE__
#endif /* LH_COMPILER_ABI_UINT16_TYPE */

/**
 * @def LH_COMPILER_ABI_INT32_TYPE
 * @brief Signed 32-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_INT32_TYPE
#    define LH_COMPILER_ABI_INT32_TYPE __INT32_TYPE__
#endif /* LH_COMPILER_ABI_INT32_TYPE */

/**
 * @def LH_COMPILER_ABI_UINT32_TYPE
 * @brief Unsigned 32-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_UINT32_TYPE
#    define LH_COMPILER_ABI_UINT32_TYPE __UINT32_TYPE__
#endif /* LH_COMPILER_ABI_UINT32_TYPE */

/**
 * @def LH_COMPILER_ABI_INT64_TYPE
 * @brief Signed 64-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_INT64_TYPE
#    define LH_COMPILER_ABI_INT64_TYPE __INT64_TYPE__
#endif /* LH_COMPILER_ABI_INT64_TYPE */

/**
 * @def LH_COMPILER_ABI_UINT64_TYPE
 * @brief Unsigned 64-bit ABI type.
 */
#ifndef LH_COMPILER_ABI_UINT64_TYPE
#    define LH_COMPILER_ABI_UINT64_TYPE __UINT64_TYPE__
#endif /* LH_COMPILER_ABI_UINT64_TYPE */

/**
 * @def LH_COMPILER_ABI_SIZE_TYPE
 * @brief Native object size ABI type.
 */
#ifndef LH_COMPILER_ABI_SIZE_TYPE
#    define LH_COMPILER_ABI_SIZE_TYPE __SIZE_TYPE__
#endif /* LH_COMPILER_ABI_SIZE_TYPE */

/**
 * @def LH_COMPILER_ABI_PTRDIFF_TYPE
 * @brief Native signed pointer difference ABI type.
 */
#ifndef LH_COMPILER_ABI_PTRDIFF_TYPE
#    define LH_COMPILER_ABI_PTRDIFF_TYPE __PTRDIFF_TYPE__
#endif /* LH_COMPILER_ABI_PTRDIFF_TYPE */

/**
 * @def LH_COMPILER_ABI_INTPTR_TYPE
 * @brief Signed pointer-sized integer ABI type.
 */
#ifndef LH_COMPILER_ABI_INTPTR_TYPE
#    define LH_COMPILER_ABI_INTPTR_TYPE __INTPTR_TYPE__
#endif /* LH_COMPILER_ABI_INTPTR_TYPE */

/**
 * @def LH_COMPILER_ABI_UINTPTR_TYPE
 * @brief Unsigned pointer-sized integer ABI type.
 */
#ifndef LH_COMPILER_ABI_UINTPTR_TYPE
#    define LH_COMPILER_ABI_UINTPTR_TYPE __UINTPTR_TYPE__
#endif /* LH_COMPILER_ABI_UINTPTR_TYPE */

/**
 * @def LH_COMPILER_ABI_SIZE_MAX
 * @brief Maximum native object size.
 */
#ifndef LH_COMPILER_ABI_SIZE_MAX
#    define LH_COMPILER_ABI_SIZE_MAX __SIZE_MAX__
#endif /* LH_COMPILER_ABI_SIZE_MAX */

/**
 * @def LH_COMPILER_ABI_PTRDIFF_MAX
 * @brief Maximum signed pointer difference.
 */
#ifndef LH_COMPILER_ABI_PTRDIFF_MAX
#    define LH_COMPILER_ABI_PTRDIFF_MAX __PTRDIFF_MAX__
#endif /* LH_COMPILER_ABI_PTRDIFF_MAX */

/**
 * @def LH_COMPILER_ABI_INTPTR_MAX
 * @brief Maximum signed pointer-sized integer.
 */
#ifndef LH_COMPILER_ABI_INTPTR_MAX
#    define LH_COMPILER_ABI_INTPTR_MAX __INTPTR_MAX__
#endif /* LH_COMPILER_ABI_INTPTR_MAX */

/**
 * @def LH_COMPILER_ABI_UINTPTR_MAX
 * @brief Maximum unsigned pointer-sized integer.
 */
#ifndef LH_COMPILER_ABI_UINTPTR_MAX
#    define LH_COMPILER_ABI_UINTPTR_MAX __UINTPTR_MAX__
#endif /* LH_COMPILER_ABI_UINTPTR_MAX */

#endif /* LH_COMPILER_BUILTIN_H */
