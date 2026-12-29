/**
 * @file
 * @brief FAT16 on-disk constants; byte offsets are independent of host alignment.
 */
#ifndef CNOR_FAT16_FORMAT_H
#define CNOR_FAT16_FORMAT_H
/**
 * @brief Minimum boot record bytes.
 */
#ifndef CNOR_FAT16_BOOT_BYTES
#    define CNOR_FAT16_BOOT_BYTES 512u
#endif
/**
 * @brief Offset of the boot record signature.
 */
#ifndef CNOR_FAT16_SIGNATURE_OFFSET
#    define CNOR_FAT16_SIGNATURE_OFFSET 510u
#endif
/**
 * @brief Required little-endian boot signature.
 */
#ifndef CNOR_FAT16_SIGNATURE
#    define CNOR_FAT16_SIGNATURE 0xaa55u
#endif
/**
 * @brief BPB logical sector size offset.
 */
#ifndef CNOR_FAT16_SECTOR_OFFSET
#    define CNOR_FAT16_SECTOR_OFFSET 11u
#endif
/**
 * @brief BPB sectors per cluster offset.
 */
#ifndef CNOR_FAT16_CLUSTER_OFFSET
#    define CNOR_FAT16_CLUSTER_OFFSET 13u
#endif
/**
 * @brief BPB reserved sector count offset.
 */
#ifndef CNOR_FAT16_RESERVED_OFFSET
#    define CNOR_FAT16_RESERVED_OFFSET 14u
#endif
/**
 * @brief BPB allocation table count offset.
 */
#ifndef CNOR_FAT16_COPIES_OFFSET
#    define CNOR_FAT16_COPIES_OFFSET 16u
#endif
/**
 * @brief BPB root directory entry count offset.
 */
#ifndef CNOR_FAT16_ROOT_OFFSET
#    define CNOR_FAT16_ROOT_OFFSET 17u
#endif
/**
 * @brief BPB 16-bit volume sector count offset.
 */
#ifndef CNOR_FAT16_TOTAL16_OFFSET
#    define CNOR_FAT16_TOTAL16_OFFSET 19u
#endif
/**
 * @brief BPB sectors per allocation table offset.
 */
#ifndef CNOR_FAT16_FAT_OFFSET
#    define CNOR_FAT16_FAT_OFFSET 22u
#endif
/**
 * @brief BPB 32-bit volume sector count offset.
 */
#ifndef CNOR_FAT16_TOTAL32_OFFSET
#    define CNOR_FAT16_TOTAL32_OFFSET 32u
#endif
/**
 * @brief Minimum supported filesystem sector size.
 */
#ifndef CNOR_FAT16_SECTOR_MIN
#    define CNOR_FAT16_SECTOR_MIN 512u
#endif
/**
 * @brief Maximum supported filesystem sector size.
 */
#ifndef CNOR_FAT16_SECTOR_MAX
#    define CNOR_FAT16_SECTOR_MAX 4096u
#endif
/**
 * @brief Maximum sectors per cluster.
 */
#ifndef CNOR_FAT16_CLUSTER_SECTORS_MAX
#    define CNOR_FAT16_CLUSTER_SECTORS_MAX 128u
#endif
/**
 * @brief Largest cluster size supported by this conservative FAT16 subset, in bytes.
 */
#ifndef CNOR_FAT16_CLUSTER_BYTES_MAX
#    define CNOR_FAT16_CLUSTER_BYTES_MAX 32768u
#endif
/**
 * @brief Minimum cluster count identifying FAT16.
 */
#ifndef CNOR_FAT16_CLUSTERS_MIN
#    define CNOR_FAT16_CLUSTERS_MIN 4085u
#endif
/**
 * @brief Exclusive FAT16 cluster count limit.
 */
#ifndef CNOR_FAT16_CLUSTERS_LIMIT
#    define CNOR_FAT16_CLUSTERS_LIMIT 65525u
#endif
/**
 * @brief First data cluster number.
 */
#ifndef CNOR_FAT16_FIRST_CLUSTER
#    define CNOR_FAT16_FIRST_CLUSTER 2u
#endif
/**
 * @brief Largest unreserved data cluster number.
 */
#ifndef CNOR_FAT16_LAST_CLUSTER
#    define CNOR_FAT16_LAST_CLUSTER 0xffefu
#endif
/**
 * @brief Minimum end-of-chain marker.
 */
#ifndef CNOR_FAT16_END_CLUSTER
#    define CNOR_FAT16_END_CLUSTER 0xfff8u
#endif
/**
 * @brief Byte width of a FAT16 allocation entry.
 */
#ifndef CNOR_FAT16_FAT_ENTRY_BYTES
#    define CNOR_FAT16_FAT_ENTRY_BYTES 2u
#endif
/**
 * @brief Byte width of an on-disk directory entry.
 */
#ifndef CNOR_FAT16_ENTRY_BYTES
#    define CNOR_FAT16_ENTRY_BYTES 32u
#endif
/**
 * @brief Byte width of the padded short directory name.
 */
#ifndef CNOR_FAT16_NAME_BYTES
#    define CNOR_FAT16_NAME_BYTES 11u
#endif
/**
 * @brief Byte width of the short name stem.
 */
#ifndef CNOR_FAT16_BASE_BYTES
#    define CNOR_FAT16_BASE_BYTES 8u
#endif
/**
 * @brief Byte width of the short name extension.
 */
#ifndef CNOR_FAT16_EXT_BYTES
#    define CNOR_FAT16_EXT_BYTES 3u
#endif
/**
 * @brief Directory entry attribute byte offset.
 */
#ifndef CNOR_FAT16_ATTR_OFFSET
#    define CNOR_FAT16_ATTR_OFFSET 11u
#endif
/**
 * @brief Volume label attribute; also excludes long-name records.
 */
#ifndef CNOR_FAT16_ATTR_VOLUME
#    define CNOR_FAT16_ATTR_VOLUME 0x08u
#endif
/**
 * @brief Directory attribute.
 */
#ifndef CNOR_FAT16_ATTR_DIRECTORY
#    define CNOR_FAT16_ATTR_DIRECTORY 0x10u
#endif
/**
 * @brief Reserved directory attribute bits.
 */
#ifndef CNOR_FAT16_ATTR_RESERVED
#    define CNOR_FAT16_ATTR_RESERVED 0xc0u
#endif
/**
 * @brief Directory first-cluster high word offset, zero for this FAT16 subset.
 */
#ifndef CNOR_FAT16_HIGH_OFFSET
#    define CNOR_FAT16_HIGH_OFFSET 20u
#endif
/**
 * @brief Directory first-cluster low word offset.
 */
#ifndef CNOR_FAT16_LOW_OFFSET
#    define CNOR_FAT16_LOW_OFFSET 26u
#endif
/**
 * @brief Directory regular-file length offset.
 */
#ifndef CNOR_FAT16_SIZE_OFFSET
#    define CNOR_FAT16_SIZE_OFFSET 28u
#endif
/**
 * @brief Deleted directory entry marker.
 */
#ifndef CNOR_FAT16_DELETED
#    define CNOR_FAT16_DELETED 0xe5u
#endif
/**
 * @brief Number of reserved allocation entries.
 */
#ifndef CNOR_FAT16_FAT_RESERVED
#    define CNOR_FAT16_FAT_RESERVED 2u
#endif
/**
 * @brief Bit width of one on-disk byte.
 */
#ifndef CNOR_FAT16_BYTE_SHIFT
#    define CNOR_FAT16_BYTE_SHIFT 8u
#endif
#endif
