/**
 * @file
 * @brief Constants from flattened Devicetree version 17.
 */
#ifndef CNOR_FDT_FORMAT_H
#define CNOR_FDT_FORMAT_H

/**
 * @brief Flattened tree signature.
 */
#ifndef CNOR_FDT_MAGIC
#    define CNOR_FDT_MAGIC 0xd00dfeedu

#endif /* CNOR_FDT_MAGIC */

/**
 * @brief Supported binary format version.
 */
#ifndef CNOR_FDT_VERSION
#    define CNOR_FDT_VERSION 17u

#endif /* CNOR_FDT_VERSION */

/**
 * @brief Supported backward-compatible version.
 */
#ifndef CNOR_FDT_COMPAT_VERSION
#    define CNOR_FDT_COMPAT_VERSION 16u

#endif /* CNOR_FDT_COMPAT_VERSION */

/**
 * @brief Version 17 header size in bytes.
 */
#ifndef CNOR_FDT_HEADER_SIZE
#    define CNOR_FDT_HEADER_SIZE 40u

#endif /* CNOR_FDT_HEADER_SIZE */

/**
 * @brief Total blob size field offset.
 */
#ifndef CNOR_FDT_TOTAL_OFFSET
#    define CNOR_FDT_TOTAL_OFFSET 4u

#endif /* CNOR_FDT_TOTAL_OFFSET */

/**
 * @brief Structure block offset field.
 */
#ifndef CNOR_FDT_STRUCT_OFFSET
#    define CNOR_FDT_STRUCT_OFFSET 8u

#endif /* CNOR_FDT_STRUCT_OFFSET */

/**
 * @brief Strings block offset field.
 */
#ifndef CNOR_FDT_STRINGS_OFFSET
#    define CNOR_FDT_STRINGS_OFFSET 12u

#endif /* CNOR_FDT_STRINGS_OFFSET */

/**
 * @brief Reservation block offset field.
 */
#ifndef CNOR_FDT_RESERVE_OFFSET
#    define CNOR_FDT_RESERVE_OFFSET 16u

#endif /* CNOR_FDT_RESERVE_OFFSET */

/**
 * @brief Version field offset.
 */
#ifndef CNOR_FDT_VERSION_OFFSET
#    define CNOR_FDT_VERSION_OFFSET 20u

#endif /* CNOR_FDT_VERSION_OFFSET */

/**
 * @brief Last compatible version field offset.
 */
#ifndef CNOR_FDT_COMPAT_OFFSET
#    define CNOR_FDT_COMPAT_OFFSET 24u

#endif /* CNOR_FDT_COMPAT_OFFSET */

/**
 * @brief Strings block length field offset.
 */
#ifndef CNOR_FDT_STRINGS_SIZE_OFFSET
#    define CNOR_FDT_STRINGS_SIZE_OFFSET 32u

#endif /* CNOR_FDT_STRINGS_SIZE_OFFSET */

/**
 * @brief Structure block length field offset.
 */
#ifndef CNOR_FDT_STRUCT_SIZE_OFFSET
#    define CNOR_FDT_STRUCT_SIZE_OFFSET 36u

#endif /* CNOR_FDT_STRUCT_SIZE_OFFSET */

/**
 * @brief Size of a big-endian cell in bytes.
 */
#ifndef CNOR_FDT_CELL_BYTES
#    define CNOR_FDT_CELL_BYTES 4u

#endif /* CNOR_FDT_CELL_BYTES */

/**
 * @brief Size of a reservation pair in bytes.
 */
#ifndef CNOR_FDT_RESERVE_ENTRY_BYTES
#    define CNOR_FDT_RESERVE_ENTRY_BYTES 16u

#endif /* CNOR_FDT_RESERVE_ENTRY_BYTES */

/**
 * @brief Reservation block alignment in bytes.
 */
#ifndef CNOR_FDT_RESERVE_ALIGNMENT
#    define CNOR_FDT_RESERVE_ALIGNMENT 8u

#endif /* CNOR_FDT_RESERVE_ALIGNMENT */

/**
 * @brief Begin a named node.
 */
#ifndef CNOR_FDT_BEGIN_NODE
#    define CNOR_FDT_BEGIN_NODE 1u

#endif /* CNOR_FDT_BEGIN_NODE */

/**
 * @brief End the current node.
 */
#ifndef CNOR_FDT_END_NODE
#    define CNOR_FDT_END_NODE 2u

#endif /* CNOR_FDT_END_NODE */

/**
 * @brief Encoded node property.
 */
#ifndef CNOR_FDT_PROP
#    define CNOR_FDT_PROP 3u

#endif /* CNOR_FDT_PROP */

/**
 * @brief No-operation token.
 */
#ifndef CNOR_FDT_NOP
#    define CNOR_FDT_NOP 4u

#endif /* CNOR_FDT_NOP */

/**
 * @brief End of the structure block.
 */
#ifndef CNOR_FDT_END
#    define CNOR_FDT_END 9u

#endif /* CNOR_FDT_END */

/**
 * @brief Maximum supported node nesting, including the root.
 */
#ifndef CNOR_FDT_MAX_DEPTH
#    define CNOR_FDT_MAX_DEPTH 32u

#endif /* CNOR_FDT_MAX_DEPTH */

#if CNOR_FDT_MAX_DEPTH < 1u
#    error "A flattened tree must have room for a root"

#endif /* CNOR_FDT_MAX_DEPTH < 1u */

#endif /* CNOR_FDT_FORMAT_H */
