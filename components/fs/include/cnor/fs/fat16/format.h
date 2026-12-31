/**
 * @file
 * @brief FAT16 format constants and compatibility aliases.
 */
#ifndef CNOR_FS_FAT16_FORMAT_H
#define CNOR_FS_FAT16_FORMAT_H

#include "cnor/fs/fat/format.h"
/**
 * @brief Minimum boot record bytes.
 */
#ifndef CNOR_FS_FAT16_BOOT_BYTES
#    define CNOR_FS_FAT16_BOOT_BYTES CNOR_FS_FAT_BOOT_BYTES
#endif /* CNOR_FS_FAT16_BOOT_BYTES */
/**
 * @brief Offset of the boot record signature.
 */
#ifndef CNOR_FS_FAT16_SIGNATURE_OFFSET
#    define CNOR_FS_FAT16_SIGNATURE_OFFSET CNOR_FS_FAT_SIGNATURE_OFFSET
#endif /* CNOR_FS_FAT16_SIGNATURE_OFFSET */
/**
 * @brief Required little-endian boot signature.
 */
#ifndef CNOR_FS_FAT16_SIGNATURE
#    define CNOR_FS_FAT16_SIGNATURE CNOR_FS_FAT_SIGNATURE
#endif /* CNOR_FS_FAT16_SIGNATURE */
/**
 * @brief BPB logical sector size offset.
 */
#ifndef CNOR_FS_FAT16_SECTOR_OFFSET
#    define CNOR_FS_FAT16_SECTOR_OFFSET CNOR_FS_FAT_SECTOR_OFFSET
#endif /* CNOR_FS_FAT16_SECTOR_OFFSET */
/**
 * @brief BPB sectors per cluster offset.
 */
#ifndef CNOR_FS_FAT16_CLUSTER_OFFSET
#    define CNOR_FS_FAT16_CLUSTER_OFFSET CNOR_FS_FAT_CLUSTER_OFFSET
#endif /* CNOR_FS_FAT16_CLUSTER_OFFSET */
/**
 * @brief BPB reserved sector count offset.
 */
#ifndef CNOR_FS_FAT16_RESERVED_OFFSET
#    define CNOR_FS_FAT16_RESERVED_OFFSET CNOR_FS_FAT_RESERVED_OFFSET
#endif /* CNOR_FS_FAT16_RESERVED_OFFSET */
/**
 * @brief BPB allocation table count offset.
 */
#ifndef CNOR_FS_FAT16_COPIES_OFFSET
#    define CNOR_FS_FAT16_COPIES_OFFSET CNOR_FS_FAT_COPIES_OFFSET
#endif /* CNOR_FS_FAT16_COPIES_OFFSET */
/**
 * @brief BPB root directory entry count offset.
 */
#ifndef CNOR_FS_FAT16_ROOT_OFFSET
#    define CNOR_FS_FAT16_ROOT_OFFSET CNOR_FS_FAT_ROOT_OFFSET
#endif /* CNOR_FS_FAT16_ROOT_OFFSET */
/**
 * @brief BPB 16-bit volume sector count offset.
 */
#ifndef CNOR_FS_FAT16_TOTAL16_OFFSET
#    define CNOR_FS_FAT16_TOTAL16_OFFSET CNOR_FS_FAT_TOTAL16_OFFSET
#endif /* CNOR_FS_FAT16_TOTAL16_OFFSET */
/**
 * @brief BPB sectors per allocation table offset.
 */
#ifndef CNOR_FS_FAT16_FAT_OFFSET
#    define CNOR_FS_FAT16_FAT_OFFSET CNOR_FS_FAT_FAT_OFFSET
#endif /* CNOR_FS_FAT16_FAT_OFFSET */
/**
 * @brief BPB 32-bit volume sector count offset.
 */
#ifndef CNOR_FS_FAT16_TOTAL32_OFFSET
#    define CNOR_FS_FAT16_TOTAL32_OFFSET CNOR_FS_FAT_TOTAL32_OFFSET
#endif /* CNOR_FS_FAT16_TOTAL32_OFFSET */
/**
 * @brief Minimum supported filesystem sector size.
 */
#ifndef CNOR_FS_FAT16_SECTOR_MIN
#    define CNOR_FS_FAT16_SECTOR_MIN CNOR_FS_FAT_SECTOR_MIN
#endif /* CNOR_FS_FAT16_SECTOR_MIN */
/**
 * @brief Maximum supported filesystem sector size.
 */
#ifndef CNOR_FS_FAT16_SECTOR_MAX
#    define CNOR_FS_FAT16_SECTOR_MAX CNOR_FS_FAT_SECTOR_MAX
#endif /* CNOR_FS_FAT16_SECTOR_MAX */
/**
 * @brief Maximum sectors per cluster.
 */
#ifndef CNOR_FS_FAT16_CLUSTER_SECTORS_MAX
#    define CNOR_FS_FAT16_CLUSTER_SECTORS_MAX CNOR_FS_FAT_CLUSTER_SECTORS_MAX
#endif /* CNOR_FS_FAT16_CLUSTER_SECTORS_MAX */
/**
 * @brief Largest cluster size supported by this conservative FAT16 subset, in bytes.
 */
#ifndef CNOR_FS_FAT16_CLUSTER_BYTES_MAX
#    define CNOR_FS_FAT16_CLUSTER_BYTES_MAX CNOR_FS_FAT_CLUSTER_BYTES_MAX
#endif /* CNOR_FS_FAT16_CLUSTER_BYTES_MAX */
/**
 * @brief Minimum cluster count identifying FAT16.
 */
#ifndef CNOR_FS_FAT16_CLUSTERS_MIN
#    define CNOR_FS_FAT16_CLUSTERS_MIN CNOR_FS_FAT_CLUSTERS_MIN
#endif /* CNOR_FS_FAT16_CLUSTERS_MIN */
/**
 * @brief Exclusive FAT16 cluster count limit.
 */
#ifndef CNOR_FS_FAT16_CLUSTERS_LIMIT
#    define CNOR_FS_FAT16_CLUSTERS_LIMIT CNOR_FS_FAT_CLUSTERS_LIMIT
#endif /* CNOR_FS_FAT16_CLUSTERS_LIMIT */
/**
 * @brief First data cluster number.
 */
#ifndef CNOR_FS_FAT16_FIRST_CLUSTER
#    define CNOR_FS_FAT16_FIRST_CLUSTER CNOR_FS_FAT_FIRST_CLUSTER
#endif /* CNOR_FS_FAT16_FIRST_CLUSTER */
/**
 * @brief Largest unreserved data cluster number.
 */
#ifndef CNOR_FS_FAT16_LAST_CLUSTER
#    define CNOR_FS_FAT16_LAST_CLUSTER CNOR_FS_FAT_LAST_CLUSTER
#endif /* CNOR_FS_FAT16_LAST_CLUSTER */
/**
 * @brief Minimum end-of-chain marker.
 */
#ifndef CNOR_FS_FAT16_END_CLUSTER
#    define CNOR_FS_FAT16_END_CLUSTER CNOR_FS_FAT_END_CLUSTER
#endif /* CNOR_FS_FAT16_END_CLUSTER */
/**
 * @brief Byte width of a FAT16 allocation entry.
 */
#ifndef CNOR_FS_FAT16_FAT_ENTRY_BYTES
#    define CNOR_FS_FAT16_FAT_ENTRY_BYTES CNOR_FS_FAT_FAT_ENTRY_BYTES
#endif /* CNOR_FS_FAT16_FAT_ENTRY_BYTES */
/**
 * @brief Byte width of an on-disk directory entry.
 */
#ifndef CNOR_FS_FAT16_ENTRY_BYTES
#    define CNOR_FS_FAT16_ENTRY_BYTES CNOR_FS_FAT_ENTRY_BYTES
#endif /* CNOR_FS_FAT16_ENTRY_BYTES */
/**
 * @brief Byte width of the padded short directory name.
 */
#ifndef CNOR_FS_FAT16_NAME_BYTES
#    define CNOR_FS_FAT16_NAME_BYTES CNOR_FS_FAT_NAME_BYTES
#endif /* CNOR_FS_FAT16_NAME_BYTES */
/**
 * @brief Byte width of the short name stem.
 */
#ifndef CNOR_FS_FAT16_BASE_BYTES
#    define CNOR_FS_FAT16_BASE_BYTES CNOR_FS_FAT_BASE_BYTES
#endif /* CNOR_FS_FAT16_BASE_BYTES */
/**
 * @brief Byte width of the short name extension.
 */
#ifndef CNOR_FS_FAT16_EXT_BYTES
#    define CNOR_FS_FAT16_EXT_BYTES CNOR_FS_FAT_EXT_BYTES
#endif /* CNOR_FS_FAT16_EXT_BYTES */
/**
 * @brief Directory entry attribute byte offset.
 */
#ifndef CNOR_FS_FAT16_ATTR_OFFSET
#    define CNOR_FS_FAT16_ATTR_OFFSET CNOR_FS_FAT_ATTR_OFFSET
#endif /* CNOR_FS_FAT16_ATTR_OFFSET */
/**
 * @brief Volume label attribute; also excludes long-name records.
 */
#ifndef CNOR_FS_FAT16_ATTR_VOLUME
#    define CNOR_FS_FAT16_ATTR_VOLUME CNOR_FS_FAT_ATTR_VOLUME
#endif /* CNOR_FS_FAT16_ATTR_VOLUME */
/**
 * @brief Directory attribute.
 */
#ifndef CNOR_FS_FAT16_ATTR_DIRECTORY
#    define CNOR_FS_FAT16_ATTR_DIRECTORY CNOR_FS_FAT_ATTR_DIRECTORY
#endif /* CNOR_FS_FAT16_ATTR_DIRECTORY */
/**
 * @brief Reserved directory attribute bits.
 */
#ifndef CNOR_FS_FAT16_ATTR_RESERVED
#    define CNOR_FS_FAT16_ATTR_RESERVED CNOR_FS_FAT_ATTR_RESERVED
#endif /* CNOR_FS_FAT16_ATTR_RESERVED */
/**
 * @brief Directory first-cluster high word offset, zero for this FAT16 subset.
 */
#ifndef CNOR_FS_FAT16_HIGH_OFFSET
#    define CNOR_FS_FAT16_HIGH_OFFSET CNOR_FS_FAT_HIGH_OFFSET
#endif /* CNOR_FS_FAT16_HIGH_OFFSET */
/**
 * @brief Directory first-cluster low word offset.
 */
#ifndef CNOR_FS_FAT16_LOW_OFFSET
#    define CNOR_FS_FAT16_LOW_OFFSET CNOR_FS_FAT_LOW_OFFSET
#endif /* CNOR_FS_FAT16_LOW_OFFSET */
/**
 * @brief Directory regular-file length offset.
 */
#ifndef CNOR_FS_FAT16_SIZE_OFFSET
#    define CNOR_FS_FAT16_SIZE_OFFSET CNOR_FS_FAT_SIZE_OFFSET
#endif /* CNOR_FS_FAT16_SIZE_OFFSET */
/**
 * @brief Deleted directory entry marker.
 */
#ifndef CNOR_FS_FAT16_DELETED
#    define CNOR_FS_FAT16_DELETED CNOR_FS_FAT_DELETED
#endif /* CNOR_FS_FAT16_DELETED */
/**
 * @brief Number of reserved allocation entries.
 */
#ifndef CNOR_FS_FAT16_FAT_RESERVED
#    define CNOR_FS_FAT16_FAT_RESERVED CNOR_FS_FAT_FAT_RESERVED
#endif /* CNOR_FS_FAT16_FAT_RESERVED */
/**
 * @brief Bit width of one on-disk byte.
 */
#ifndef CNOR_FS_FAT16_BYTE_SHIFT
#    define CNOR_FS_FAT16_BYTE_SHIFT CNOR_FS_FAT_BYTE_SHIFT
#endif /* CNOR_FS_FAT16_BYTE_SHIFT */

#endif /* CNOR_FS_FAT16_FORMAT_H */
