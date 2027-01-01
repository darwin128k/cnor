/**
 * @file
 * @brief Multiboot v1 wire layout constants.
 *
 * The external adapter interprets these offsets; the kernel never sees them.
 */
#ifndef CNOR_MULTIBOOT_LAYOUT_H
#define CNOR_MULTIBOOT_LAYOUT_H

/**
 * @brief Magic supplied in EAX by the loader.
 */
#ifndef CNOR_MULTIBOOT_LOADER_MAGIC
#    define CNOR_MULTIBOOT_LOADER_MAGIC 0x2BADB002u
#endif /* CNOR_MULTIBOOT_LOADER_MAGIC */

/**
 * @brief Bit indicating that a memory map is present.
 */
#ifndef CNOR_MULTIBOOT_MAP_FLAG
#    define CNOR_MULTIBOOT_MAP_FLAG (1u << 6)
#endif /* CNOR_MULTIBOOT_MAP_FLAG */

/**
 * @brief Bit indicating that a command line is present.
 */
#ifndef CNOR_MULTIBOOT_COMMAND_FLAG
#    define CNOR_MULTIBOOT_COMMAND_FLAG (1u << 2)
#endif /* CNOR_MULTIBOOT_COMMAND_FLAG */

/**
 * @brief Byte offset of the command line address in the information record.
 */
#ifndef CNOR_MULTIBOOT_COMMAND_OFFSET
#    define CNOR_MULTIBOOT_COMMAND_OFFSET 16u
#endif /* CNOR_MULTIBOOT_COMMAND_OFFSET */

/**
 * @brief Bit indicating the presence of a loader module list.
 */
#ifndef CNOR_MULTIBOOT_MODULES_FLAG
#    define CNOR_MULTIBOOT_MODULES_FLAG (1u << 3)
#endif /* CNOR_MULTIBOOT_MODULES_FLAG */

/**
 * @brief Offset of the loader module count in bytes.
 */
#ifndef CNOR_MULTIBOOT_MODULE_COUNT_OFFSET
#    define CNOR_MULTIBOOT_MODULE_COUNT_OFFSET 20u
#endif /* CNOR_MULTIBOOT_MODULE_COUNT_OFFSET */

/**
 * @brief Byte offset of flags in the information record.
 */
#ifndef CNOR_MULTIBOOT_FLAGS_OFFSET
#    define CNOR_MULTIBOOT_FLAGS_OFFSET 0u
#endif /* CNOR_MULTIBOOT_FLAGS_OFFSET */

/**
 * @brief Byte offset of the memory map size in the information record.
 */
#ifndef CNOR_MULTIBOOT_MAP_LENGTH_OFFSET
#    define CNOR_MULTIBOOT_MAP_LENGTH_OFFSET 44u
#endif /* CNOR_MULTIBOOT_MAP_LENGTH_OFFSET */

/**
 * @brief Byte offset of the memory map address in the information record.
 */
#ifndef CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET
#    define CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET 48u
#endif /* CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET */

/**
 * @brief Size field preceding each memory map record, in bytes.
 */
#ifndef CNOR_MULTIBOOT_ENTRY_PREFIX
#    define CNOR_MULTIBOOT_ENTRY_PREFIX 4u
#endif /* CNOR_MULTIBOOT_ENTRY_PREFIX */

/**
 * @brief Minimum payload size of a memory map record, in bytes.
 */
#ifndef CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN
#    define CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN 20u
#endif /* CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN */

/**
 * @brief Byte offset of the physical base within the full record.
 */
#ifndef CNOR_MULTIBOOT_ENTRY_BASE_OFFSET
#    define CNOR_MULTIBOOT_ENTRY_BASE_OFFSET 4u
#endif /* CNOR_MULTIBOOT_ENTRY_BASE_OFFSET */

/**
 * @brief Byte offset of the physical length within the full record.
 */
#ifndef CNOR_MULTIBOOT_ENTRY_LENGTH_OFFSET
#    define CNOR_MULTIBOOT_ENTRY_LENGTH_OFFSET 12u
#endif /* CNOR_MULTIBOOT_ENTRY_LENGTH_OFFSET */

/**
 * @brief Byte offset of the region classification within the full record.
 */
#ifndef CNOR_MULTIBOOT_ENTRY_TYPE_OFFSET
#    define CNOR_MULTIBOOT_ENTRY_TYPE_OFFSET 20u
#endif /* CNOR_MULTIBOOT_ENTRY_TYPE_OFFSET */

/**
 * @brief Multiboot memory classification indicating available RAM.
 */
#ifndef CNOR_MULTIBOOT_MEMORY_AVAILABLE
#    define CNOR_MULTIBOOT_MEMORY_AVAILABLE 1u
#endif /* CNOR_MULTIBOOT_MEMORY_AVAILABLE */

/**
 * @brief Width of a protocol octet in bits.
 */
#ifndef CNOR_MULTIBOOT_OCTET_BITS
#    define CNOR_MULTIBOOT_OCTET_BITS 8u
#endif /* CNOR_MULTIBOOT_OCTET_BITS */

#endif /* CNOR_MULTIBOOT_LAYOUT_H */
