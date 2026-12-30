/**
 * @file
 * @brief Compiler ABI adapter using target-specific predefined integer types.
 */
#ifndef CNOR_TYPES_COMPILER_BUILTIN_H
#define CNOR_TYPES_COMPILER_BUILTIN_H
/**
 * @brief Signed 8-bit ABI type.
 */
#ifndef CNOR_ABI_INT8_TYPE
#    define CNOR_ABI_INT8_TYPE __INT8_TYPE__
#endif

/**
 * @brief Unsigned 8-bit ABI type.
 */
#ifndef CNOR_ABI_UINT8_TYPE
#    define CNOR_ABI_UINT8_TYPE __UINT8_TYPE__
#endif

/**
 * @brief Signed 16-bit ABI type.
 */
#ifndef CNOR_ABI_INT16_TYPE
#    define CNOR_ABI_INT16_TYPE __INT16_TYPE__
#endif

/**
 * @brief Unsigned 16-bit ABI type.
 */
#ifndef CNOR_ABI_UINT16_TYPE
#    define CNOR_ABI_UINT16_TYPE __UINT16_TYPE__
#endif

/**
 * @brief Signed 32-bit ABI type.
 */
#ifndef CNOR_ABI_INT32_TYPE
#    define CNOR_ABI_INT32_TYPE __INT32_TYPE__
#endif

/**
 * @brief Unsigned 32-bit ABI type.
 */
#ifndef CNOR_ABI_UINT32_TYPE
#    define CNOR_ABI_UINT32_TYPE __UINT32_TYPE__
#endif

/**
 * @brief Signed 64-bit ABI type.
 */
#ifndef CNOR_ABI_INT64_TYPE
#    define CNOR_ABI_INT64_TYPE __INT64_TYPE__
#endif

/**
 * @brief Unsigned 64-bit ABI type.
 */
#ifndef CNOR_ABI_UINT64_TYPE
#    define CNOR_ABI_UINT64_TYPE __UINT64_TYPE__
#endif

/**
 * @brief Native object size ABI type.
 */
#ifndef CNOR_ABI_SIZE_TYPE
#    define CNOR_ABI_SIZE_TYPE __SIZE_TYPE__
#endif

/**
 * @brief Native signed pointer difference ABI type.
 */
#ifndef CNOR_ABI_PTRDIFF_TYPE
#    define CNOR_ABI_PTRDIFF_TYPE __PTRDIFF_TYPE__
#endif

/**
 * @brief Signed pointer-sized integer ABI type.
 */
#ifndef CNOR_ABI_INTPTR_TYPE
#    define CNOR_ABI_INTPTR_TYPE __INTPTR_TYPE__
#endif

/**
 * @brief Unsigned pointer-sized integer ABI type.
 */
#ifndef CNOR_ABI_UINTPTR_TYPE
#    define CNOR_ABI_UINTPTR_TYPE __UINTPTR_TYPE__
#endif

/**
 * @brief Maximum native object size.
 */
#ifndef CNOR_ABI_SIZE_MAX
#    define CNOR_ABI_SIZE_MAX __SIZE_MAX__
#endif

/**
 * @brief Maximum signed pointer difference.
 */
#ifndef CNOR_ABI_PTRDIFF_MAX
#    define CNOR_ABI_PTRDIFF_MAX __PTRDIFF_MAX__
#endif

/**
 * @brief Maximum signed pointer-sized integer.
 */
#ifndef CNOR_ABI_INTPTR_MAX
#    define CNOR_ABI_INTPTR_MAX __INTPTR_MAX__
#endif

/**
 * @brief Maximum unsigned pointer-sized integer.
 */
#ifndef CNOR_ABI_UINTPTR_MAX
#    define CNOR_ABI_UINTPTR_MAX __UINTPTR_MAX__
#endif

#endif
