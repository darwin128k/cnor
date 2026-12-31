/**
 * @file
 * @brief Normalized geometry of a validated FAT volume.
 */
#ifndef CNOR_FS_FAT_GEOMETRY_H
#define CNOR_FS_FAT_GEOMETRY_H

#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Byte offsets relative to the beginning of a volume.
 */
struct cnor_fs_fat_geometry
{
    /**
     * @brief Offset of the first checked allocation table.
     */
    lh_u64_t fat;
    /**
     * @brief Length of one allocation table in bytes.
     */
    lh_u64_t fat_bytes;
    /**
     * @brief Number of allocation table copies checked (one if mirroring is disabled).
     */
    lh_u32_t copies;
    /**
     * @brief Fixed FAT16 root directory offset (unused by FAT32).
     */
    lh_u64_t root;
    /**
     * @brief Number of fixed root directory entries, zero on FAT32.
     */
    lh_u32_t root_entries;
    /**
     * @brief First FAT32 root cluster, or zero for a fixed FAT16 root.
     */
    lh_u32_t root_cluster;
    /**
     * @brief First data-cluster offset.
     */
    lh_u64_t data;
    /**
     * @brief Number of data clusters.
     */
    lh_u32_t clusters;
    /**
     * @brief Data cluster size in bytes.
     */
    lh_u32_t cluster_bytes;
    /**
     * @brief Base-two logarithm of the cluster size in bytes.
     */
    lh_u32_t cluster_shift;
    /**
     * @brief Offset of the FAT32 free-cluster count, zero if the volume keeps none.
     */
    lh_u64_t free_count;
};
/**
 * @brief Alias for checked filesystem geometry.
 */
typedef struct cnor_fs_fat_geometry cnor_fs_fat_geometry_t;

#endif /* CNOR_FS_FAT_GEOMETRY_H */
