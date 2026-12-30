/**
 * @file
 * @brief GUID partition table on-disk layout constants.
 *
 * Byte offsets are independent of host alignment and of the provider's
 * logical block size.
 */
#ifndef CNOR_GPT_FORMAT_H
#define CNOR_GPT_FORMAT_H
#include "cnor/types/numeric.h"

/**
 * @brief Smallest logical sector size accepted for a GUID partition table.
 */
#ifndef CNOR_GPT_MIN_SECTOR_BYTES
#    define CNOR_GPT_MIN_SECTOR_BYTES 512u
#endif

/**
 * @brief Logical block index of the primary header.
 */
#ifndef CNOR_GPT_HEADER_BLOCK
#    define CNOR_GPT_HEADER_BLOCK 1u
#endif

/**
 * @brief Smallest accepted header size in bytes.
 */
#ifndef CNOR_GPT_HEADER_MIN_BYTES
#    define CNOR_GPT_HEADER_MIN_BYTES 92u
#endif

/**
 * @brief Largest accepted number of partition entries.
 *
 * The layout of a common GUID partition table uses 128 entries. Larger tables
 * are rejected instead of being silently truncated.
 */
#ifndef CNOR_GPT_MAX_ENTRIES
#    define CNOR_GPT_MAX_ENTRIES 128u
#endif

/**
 * @brief Smallest accepted partition entry size in bytes.
 */
#ifndef CNOR_GPT_ENTRY_MIN_BYTES
#    define CNOR_GPT_ENTRY_MIN_BYTES 128u
#endif

/**
 * @brief Offset of the header signature.
 */
#ifndef CNOR_GPT_SIGNATURE_OFFSET
#    define CNOR_GPT_SIGNATURE_OFFSET 0u
#endif

/**
 * @brief Byte width of the header signature.
 */
#ifndef CNOR_GPT_SIGNATURE_BYTES
#    define CNOR_GPT_SIGNATURE_BYTES 8u
#endif

/**
 * @brief Required little-endian header signature, bytes EFI PART.
 */
#ifndef CNOR_GPT_SIGNATURE
#    define CNOR_GPT_SIGNATURE "EFI PART"
#endif

/**
 * @brief Offset of the header revision field.
 */
#ifndef CNOR_GPT_REVISION_OFFSET
#    define CNOR_GPT_REVISION_OFFSET 8u
#endif

/**
 * @brief Only accepted header revision.
 */
#ifndef CNOR_GPT_REVISION
#    define CNOR_GPT_REVISION 0x00010000u
#endif

/**
 * @brief Offset of the header size field.
 */
#ifndef CNOR_GPT_HEADER_SIZE_OFFSET
#    define CNOR_GPT_HEADER_SIZE_OFFSET 12u
#endif

/**
 * @brief Offset of the header checksum field.
 */
#ifndef CNOR_GPT_HEADER_CRC_OFFSET
#    define CNOR_GPT_HEADER_CRC_OFFSET 16u
#endif

/**
 * @brief Byte width of a checksum field.
 */
#ifndef CNOR_GPT_CRC_BYTES
#    define CNOR_GPT_CRC_BYTES 4u
#endif

/**
 * @brief Offset of the current header logical block number.
 */
#ifndef CNOR_GPT_CURRENT_OFFSET
#    define CNOR_GPT_CURRENT_OFFSET 24u
#endif

/**
 * @brief Offset of the backup header logical block number.
 */
#ifndef CNOR_GPT_BACKUP_OFFSET
#    define CNOR_GPT_BACKUP_OFFSET 32u
#endif

/**
 * @brief Offset of the first usable logical block number.
 */
#ifndef CNOR_GPT_FIRST_USABLE_OFFSET
#    define CNOR_GPT_FIRST_USABLE_OFFSET 40u
#endif

/**
 * @brief Offset of the last usable logical block number.
 */
#ifndef CNOR_GPT_LAST_USABLE_OFFSET
#    define CNOR_GPT_LAST_USABLE_OFFSET 48u
#endif

/**
 * @brief Offset of the partition entry array logical block number.
 */
#ifndef CNOR_GPT_ENTRY_BLOCK_OFFSET
#    define CNOR_GPT_ENTRY_BLOCK_OFFSET 72u
#endif

/**
 * @brief Offset of the partition entry count field.
 */
#ifndef CNOR_GPT_ENTRY_COUNT_OFFSET
#    define CNOR_GPT_ENTRY_COUNT_OFFSET 80u
#endif

/**
 * @brief Offset of the partition entry size field.
 */
#ifndef CNOR_GPT_ENTRY_SIZE_OFFSET
#    define CNOR_GPT_ENTRY_SIZE_OFFSET 84u
#endif

/**
 * @brief Offset of the partition entry array checksum field.
 */
#ifndef CNOR_GPT_ENTRY_CRC_OFFSET
#    define CNOR_GPT_ENTRY_CRC_OFFSET 88u
#endif

/**
 * @brief Offset of the partition type identifier in an entry.
 */
#ifndef CNOR_GPT_ENTRY_TYPE_OFFSET
#    define CNOR_GPT_ENTRY_TYPE_OFFSET 0u
#endif

/**
 * @brief Offset of the partition unique identifier in an entry.
 */
#ifndef CNOR_GPT_ENTRY_ID_OFFSET
#    define CNOR_GPT_ENTRY_ID_OFFSET 16u
#endif

/**
 * @brief Byte width of a partition type or unique identifier.
 */
#ifndef CNOR_GPT_GUID_BYTES
#    define CNOR_GPT_GUID_BYTES 16u
#endif

/**
 * @brief Offset of the first logical block number in an entry.
 */
#ifndef CNOR_GPT_ENTRY_FIRST_OFFSET
#    define CNOR_GPT_ENTRY_FIRST_OFFSET 32u
#endif

/**
 * @brief Offset of the last logical block number in an entry.
 */
#ifndef CNOR_GPT_ENTRY_LAST_OFFSET
#    define CNOR_GPT_ENTRY_LAST_OFFSET 40u
#endif

/**
 * @brief Offset of the partition attributes field in an entry.
 */
#ifndef CNOR_GPT_ENTRY_ATTRIBUTES_OFFSET
#    define CNOR_GPT_ENTRY_ATTRIBUTES_OFFSET 48u
#endif

/**
 * @brief Offset of the protective partition type byte in the protective MBR.
 */
#ifndef CNOR_GPT_PROTECTIVE_TYPE_OFFSET
#    define CNOR_GPT_PROTECTIVE_TYPE_OFFSET 450u
#endif

/**
 * @brief Protective partition type byte of a GUID partition table.
 */
#ifndef CNOR_GPT_PROTECTIVE_TYPE
#    define CNOR_GPT_PROTECTIVE_TYPE 0xeeu
#endif

/**
 * @brief Offset of the protective boot signature in the protective MBR.
 */
#ifndef CNOR_GPT_PROTECTIVE_SIGNATURE_OFFSET
#    define CNOR_GPT_PROTECTIVE_SIGNATURE_OFFSET 510u
#endif

/**
 * @brief Required protective boot signature bytes.
 */
#ifndef CNOR_GPT_PROTECTIVE_SIGNATURE
#    define CNOR_GPT_PROTECTIVE_SIGNATURE 0xaa55u
#endif
#endif
