/**
 * @file
 * @brief Master boot record layout constants.
 */
#ifndef CNOR_MBR_FORMAT_H
#define CNOR_MBR_FORMAT_H
/**
 * @brief Minimum MBR size in bytes.
 */
#ifndef CNOR_MBR_BYTES
#    define CNOR_MBR_BYTES 512u
#endif
/**
 * @brief Signature offset.
 */
#ifndef CNOR_MBR_SIGNATURE_OFFSET
#    define CNOR_MBR_SIGNATURE_OFFSET 510u
#endif
/**
 * @brief Required little-endian MBR signature.
 */
#ifndef CNOR_MBR_SIGNATURE
#    define CNOR_MBR_SIGNATURE 0xaa55u
#endif
/**
 * @brief Offset of primary partition records.
 */
#ifndef CNOR_MBR_TABLE_OFFSET
#    define CNOR_MBR_TABLE_OFFSET 446u
#endif
/**
 * @brief Number of primary partition records.
 */
#ifndef CNOR_MBR_ENTRIES
#    define CNOR_MBR_ENTRIES 4u
#endif
/**
 * @brief Primary record length in bytes.
 */
#ifndef CNOR_MBR_ENTRY_BYTES
#    define CNOR_MBR_ENTRY_BYTES 16u
#endif
/**
 * @brief Bootable entry indicator.
 */
#ifndef CNOR_MBR_BOOTABLE
#    define CNOR_MBR_BOOTABLE 0x80u
#endif
/**
 * @brief Partition type field offset.
 */
#ifndef CNOR_MBR_TYPE_OFFSET
#    define CNOR_MBR_TYPE_OFFSET 4u
#endif
/**
 * @brief Starting LBA field offset.
 */
#ifndef CNOR_MBR_FIRST_OFFSET
#    define CNOR_MBR_FIRST_OFFSET 8u
#endif
/**
 * @brief Sector count field offset.
 */
#ifndef CNOR_MBR_COUNT_OFFSET
#    define CNOR_MBR_COUNT_OFFSET 12u
#endif
/**
 * @brief CHS extended partition type.
 */
#ifndef CNOR_MBR_EXTENDED
#    define CNOR_MBR_EXTENDED 0x05u
#endif
/**
 * @brief LBA extended partition type.
 */
#ifndef CNOR_MBR_EXTENDED_LBA
#    define CNOR_MBR_EXTENDED_LBA 0x0fu
#endif
/**
 * @brief Linux extended partition type.
 */
#ifndef CNOR_MBR_EXTENDED_LINUX
#    define CNOR_MBR_EXTENDED_LINUX 0x85u
#endif
/**
 * @brief GPT protective partition type.
 */
#ifndef CNOR_MBR_PROTECTIVE
#    define CNOR_MBR_PROTECTIVE 0xeeu
#endif
/**
 * @brief FAT32 primary partition type.
 */
#ifndef CNOR_MBR_FAT32
#    define CNOR_MBR_FAT32 0x0bu
#endif
/**
 * @brief FAT32 LBA primary partition type.
 */
#ifndef CNOR_MBR_FAT32_LBA
#    define CNOR_MBR_FAT32_LBA 0x0cu
#endif
/**
 * @brief Encoded byte bit count.
 */
#ifndef CNOR_MBR_BYTE_SHIFT
#    define CNOR_MBR_BYTE_SHIFT 8u
#endif
#endif
