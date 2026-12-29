/**
 * @file
 * @brief FAT16 format constants and compatibility aliases.
 */
#ifndef CNOR_FAT16_FORMAT_H
#define CNOR_FAT16_FORMAT_H
#include "adapters/storage/fat/format.h"
/**
 * @brief Minimum boot record bytes.
 */
#ifndef CNOR_FAT16_BOOT_BYTES
#    define CNOR_FAT16_BOOT_BYTES CNOR_FAT_BOOT_BYTES
#endif
/**
 * @brief Offset of the boot record signature.
 */
#ifndef CNOR_FAT16_SIGNATURE_OFFSET
#    define CNOR_FAT16_SIGNATURE_OFFSET CNOR_FAT_SIGNATURE_OFFSET
#endif
/**
 * @brief Required little-endian boot signature.
 */
#ifndef CNOR_FAT16_SIGNATURE
#    define CNOR_FAT16_SIGNATURE CNOR_FAT_SIGNATURE
#endif
/**
 * @brief BPB logical sector size offset.
 */
#ifndef CNOR_FAT16_SECTOR_OFFSET
#    define CNOR_FAT16_SECTOR_OFFSET CNOR_FAT_SECTOR_OFFSET
#endif
/**
 * @brief BPB sectors per cluster offset.
 */
#ifndef CNOR_FAT16_CLUSTER_OFFSET
#    define CNOR_FAT16_CLUSTER_OFFSET CNOR_FAT_CLUSTER_OFFSET
#endif
/**
 * @brief BPB reserved sector count offset.
 */
#ifndef CNOR_FAT16_RESERVED_OFFSET
#    define CNOR_FAT16_RESERVED_OFFSET CNOR_FAT_RESERVED_OFFSET
#endif
/**
 * @brief BPB allocation table count offset.
 */
#ifndef CNOR_FAT16_COPIES_OFFSET
#    define CNOR_FAT16_COPIES_OFFSET CNOR_FAT_COPIES_OFFSET
#endif
/**
 * @brief BPB root directory entry count offset.
 */
#ifndef CNOR_FAT16_ROOT_OFFSET
#    define CNOR_FAT16_ROOT_OFFSET CNOR_FAT_ROOT_OFFSET
#endif
/**
 * @brief BPB 16-bit volume sector count offset.
 */
#ifndef CNOR_FAT16_TOTAL16_OFFSET
#    define CNOR_FAT16_TOTAL16_OFFSET CNOR_FAT_TOTAL16_OFFSET
#endif
/**
 * @brief BPB sectors per allocation table offset.
 */
#ifndef CNOR_FAT16_FAT_OFFSET
#    define CNOR_FAT16_FAT_OFFSET CNOR_FAT_FAT_OFFSET
#endif
/**
 * @brief BPB 32-bit volume sector count offset.
 */
#ifndef CNOR_FAT16_TOTAL32_OFFSET
#    define CNOR_FAT16_TOTAL32_OFFSET CNOR_FAT_TOTAL32_OFFSET
#endif
/**
 * @brief Minimum supported filesystem sector size.
 */
#ifndef CNOR_FAT16_SECTOR_MIN
#    define CNOR_FAT16_SECTOR_MIN CNOR_FAT_SECTOR_MIN
#endif
/**
 * @brief Maximum supported filesystem sector size.
 */
#ifndef CNOR_FAT16_SECTOR_MAX
#    define CNOR_FAT16_SECTOR_MAX CNOR_FAT_SECTOR_MAX
#endif
/**
 * @brief Maximum sectors per cluster.
 */
#ifndef CNOR_FAT16_CLUSTER_SECTORS_MAX
#    define CNOR_FAT16_CLUSTER_SECTORS_MAX CNOR_FAT_CLUSTER_SECTORS_MAX
#endif
/**
 * @brief Largest cluster size supported by this conservative FAT16 subset, in bytes.
 */
#ifndef CNOR_FAT16_CLUSTER_BYTES_MAX
#    define CNOR_FAT16_CLUSTER_BYTES_MAX CNOR_FAT_CLUSTER_BYTES_MAX
#endif
/**
 * @brief Minimum cluster count identifying FAT16.
 */
#ifndef CNOR_FAT16_CLUSTERS_MIN
#    define CNOR_FAT16_CLUSTERS_MIN CNOR_FAT_CLUSTERS_MIN
#endif
/**
 * @brief Exclusive FAT16 cluster count limit.
 */
#ifndef CNOR_FAT16_CLUSTERS_LIMIT
#    define CNOR_FAT16_CLUSTERS_LIMIT CNOR_FAT_CLUSTERS_LIMIT
#endif
/**
 * @brief First data cluster number.
 */
#ifndef CNOR_FAT16_FIRST_CLUSTER
#    define CNOR_FAT16_FIRST_CLUSTER CNOR_FAT_FIRST_CLUSTER
#endif
/**
 * @brief Largest unreserved data cluster number.
 */
#ifndef CNOR_FAT16_LAST_CLUSTER
#    define CNOR_FAT16_LAST_CLUSTER CNOR_FAT_LAST_CLUSTER
#endif
/**
 * @brief Minimum end-of-chain marker.
 */
#ifndef CNOR_FAT16_END_CLUSTER
#    define CNOR_FAT16_END_CLUSTER CNOR_FAT_END_CLUSTER
#endif
/**
 * @brief Byte width of a FAT16 allocation entry.
 */
#ifndef CNOR_FAT16_FAT_ENTRY_BYTES
#    define CNOR_FAT16_FAT_ENTRY_BYTES CNOR_FAT_FAT_ENTRY_BYTES
#endif
/**
 * @brief Byte width of an on-disk directory entry.
 */
#ifndef CNOR_FAT16_ENTRY_BYTES
#    define CNOR_FAT16_ENTRY_BYTES CNOR_FAT_ENTRY_BYTES
#endif
/**
 * @brief Byte width of the padded short directory name.
 */
#ifndef CNOR_FAT16_NAME_BYTES
#    define CNOR_FAT16_NAME_BYTES CNOR_FAT_NAME_BYTES
#endif
/**
 * @brief Byte width of the short name stem.
 */
#ifndef CNOR_FAT16_BASE_BYTES
#    define CNOR_FAT16_BASE_BYTES CNOR_FAT_BASE_BYTES
#endif
/**
 * @brief Byte width of the short name extension.
 */
#ifndef CNOR_FAT16_EXT_BYTES
#    define CNOR_FAT16_EXT_BYTES CNOR_FAT_EXT_BYTES
#endif
/**
 * @brief Directory entry attribute byte offset.
 */
#ifndef CNOR_FAT16_ATTR_OFFSET
#    define CNOR_FAT16_ATTR_OFFSET CNOR_FAT_ATTR_OFFSET
#endif
/**
 * @brief Volume label attribute; also excludes long-name records.
 */
#ifndef CNOR_FAT16_ATTR_VOLUME
#    define CNOR_FAT16_ATTR_VOLUME CNOR_FAT_ATTR_VOLUME
#endif
/**
 * @brief Directory attribute.
 */
#ifndef CNOR_FAT16_ATTR_DIRECTORY
#    define CNOR_FAT16_ATTR_DIRECTORY CNOR_FAT_ATTR_DIRECTORY
#endif
/**
 * @brief Reserved directory attribute bits.
 */
#ifndef CNOR_FAT16_ATTR_RESERVED
#    define CNOR_FAT16_ATTR_RESERVED CNOR_FAT_ATTR_RESERVED
#endif
/**
 * @brief Directory first-cluster high word offset, zero for this FAT16 subset.
 */
#ifndef CNOR_FAT16_HIGH_OFFSET
#    define CNOR_FAT16_HIGH_OFFSET CNOR_FAT_HIGH_OFFSET
#endif
/**
 * @brief Directory first-cluster low word offset.
 */
#ifndef CNOR_FAT16_LOW_OFFSET
#    define CNOR_FAT16_LOW_OFFSET CNOR_FAT_LOW_OFFSET
#endif
/**
 * @brief Directory regular-file length offset.
 */
#ifndef CNOR_FAT16_SIZE_OFFSET
#    define CNOR_FAT16_SIZE_OFFSET CNOR_FAT_SIZE_OFFSET
#endif
/**
 * @brief Deleted directory entry marker.
 */
#ifndef CNOR_FAT16_DELETED
#    define CNOR_FAT16_DELETED CNOR_FAT_DELETED
#endif
/**
 * @brief Number of reserved allocation entries.
 */
#ifndef CNOR_FAT16_FAT_RESERVED
#    define CNOR_FAT16_FAT_RESERVED CNOR_FAT_FAT_RESERVED
#endif
/**
 * @brief Bit width of one on-disk byte.
 */
#ifndef CNOR_FAT16_BYTE_SHIFT
#    define CNOR_FAT16_BYTE_SHIFT CNOR_FAT_BYTE_SHIFT
#endif
#endif
