/**
 * @file
 * @brief Master boot record layout constants.
 */
#ifndef CNOR_FS_MBR_FORMAT_H
#define CNOR_FS_MBR_FORMAT_H

/**
 * @brief Minimum MBR size in bytes.
 */
#ifndef CNOR_FS_MBR_BYTES
#    define CNOR_FS_MBR_BYTES 512u
#endif /* CNOR_FS_MBR_BYTES */
/**
 * @brief Signature offset.
 */
#ifndef CNOR_FS_MBR_SIGNATURE_OFFSET
#    define CNOR_FS_MBR_SIGNATURE_OFFSET 510u
#endif /* CNOR_FS_MBR_SIGNATURE_OFFSET */
/**
 * @brief Required little-endian MBR signature.
 */
#ifndef CNOR_FS_MBR_SIGNATURE
#    define CNOR_FS_MBR_SIGNATURE 0xaa55u
#endif /* CNOR_FS_MBR_SIGNATURE */
/**
 * @brief Offset of primary partition records.
 */
#ifndef CNOR_FS_MBR_TABLE_OFFSET
#    define CNOR_FS_MBR_TABLE_OFFSET 446u
#endif /* CNOR_FS_MBR_TABLE_OFFSET */
/**
 * @brief Number of primary partition records.
 */
#ifndef CNOR_FS_MBR_ENTRIES
#    define CNOR_FS_MBR_ENTRIES 4u
#endif /* CNOR_FS_MBR_ENTRIES */
/**
 * @brief Primary record length in bytes.
 */
#ifndef CNOR_FS_MBR_ENTRY_BYTES
#    define CNOR_FS_MBR_ENTRY_BYTES 16u
#endif /* CNOR_FS_MBR_ENTRY_BYTES */
/**
 * @brief Bootable entry indicator.
 */
#ifndef CNOR_FS_MBR_BOOTABLE
#    define CNOR_FS_MBR_BOOTABLE 0x80u
#endif /* CNOR_FS_MBR_BOOTABLE */
/**
 * @brief Partition type field offset.
 */
#ifndef CNOR_FS_MBR_TYPE_OFFSET
#    define CNOR_FS_MBR_TYPE_OFFSET 4u
#endif /* CNOR_FS_MBR_TYPE_OFFSET */
/**
 * @brief Starting LBA field offset.
 */
#ifndef CNOR_FS_MBR_FIRST_OFFSET
#    define CNOR_FS_MBR_FIRST_OFFSET 8u
#endif /* CNOR_FS_MBR_FIRST_OFFSET */
/**
 * @brief Sector count field offset.
 */
#ifndef CNOR_FS_MBR_COUNT_OFFSET
#    define CNOR_FS_MBR_COUNT_OFFSET 12u
#endif /* CNOR_FS_MBR_COUNT_OFFSET */
/**
 * @brief CHS extended partition type.
 */
#ifndef CNOR_FS_MBR_EXTENDED
#    define CNOR_FS_MBR_EXTENDED 0x05u
#endif /* CNOR_FS_MBR_EXTENDED */
/**
 * @brief LBA extended partition type.
 */
#ifndef CNOR_FS_MBR_EXTENDED_LBA
#    define CNOR_FS_MBR_EXTENDED_LBA 0x0fu
#endif /* CNOR_FS_MBR_EXTENDED_LBA */
/**
 * @brief Linux extended partition type.
 */
#ifndef CNOR_FS_MBR_EXTENDED_LINUX
#    define CNOR_FS_MBR_EXTENDED_LINUX 0x85u
#endif /* CNOR_FS_MBR_EXTENDED_LINUX */
/**
 * @brief GPT protective partition type.
 */
#ifndef CNOR_FS_MBR_PROTECTIVE
#    define CNOR_FS_MBR_PROTECTIVE 0xeeu
#endif /* CNOR_FS_MBR_PROTECTIVE */
/**
 * @brief FAT32 primary partition type.
 */
#ifndef CNOR_FS_MBR_FAT32
#    define CNOR_FS_MBR_FAT32 0x0bu
#endif /* CNOR_FS_MBR_FAT32 */
/**
 * @brief FAT32 LBA primary partition type.
 */
#ifndef CNOR_FS_MBR_FAT32_LBA
#    define CNOR_FS_MBR_FAT32_LBA 0x0cu
#endif /* CNOR_FS_MBR_FAT32_LBA */
/**
 * @brief Encoded byte bit count.
 */
#ifndef CNOR_FS_MBR_BYTE_SHIFT
#    define CNOR_FS_MBR_BYTE_SHIFT 8u
#endif /* CNOR_FS_MBR_BYTE_SHIFT */

#endif /* CNOR_FS_MBR_FORMAT_H */
