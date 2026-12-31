/**
 * @file
 * @brief Normalized geometry of a validated FAT volume.
 */
#ifndef CNOR_FS_FAT_GEOMETRY_H
#define CNOR_FS_FAT_GEOMETRY_H

#include "lh/numeric/fixed/types.h"

/**
 * @brief Byte offsets relative to the beginning of a volume.
 */
struct cnor_fs_fat_geometry
{
    /**
     * @brief Offset of the first checked allocation table.
     */
    lh_uint64_t fat;
    /**
     * @brief Length of one allocation table in bytes.
     */
    lh_uint64_t fat_bytes;
    /**
     * @brief Number of allocation table copies checked (one if mirroring is disabled).
     */
    lh_uint32_t copies;
    /**
     * @brief Fixed FAT16 root directory offset (unused by FAT32).
     */
    lh_uint64_t root;
    /**
     * @brief Number of fixed root directory entries, zero on FAT32.
     */
    lh_uint32_t root_entries;
    /**
     * @brief First FAT32 root cluster, or zero for a fixed FAT16 root.
     */
    lh_uint32_t root_cluster;
    /**
     * @brief First data-cluster offset.
     */
    lh_uint64_t data;
    /**
     * @brief Number of data clusters.
     */
    lh_uint32_t clusters;
    /**
     * @brief Data cluster size in bytes.
     */
    lh_uint32_t cluster_bytes;
    /**
     * @brief Base-two logarithm of the cluster size in bytes.
     */
    lh_uint32_t cluster_shift;
};
/**
 * @brief Alias for checked filesystem geometry.
 */
typedef struct cnor_fs_fat_geometry cnor_fs_fat_geometry_t;

#endif /* CNOR_FS_FAT_GEOMETRY_H */
