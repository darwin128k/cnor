/**
 * @file
 * @brief Normalized geometry of a validated FAT volume.
 */
#ifndef CNOR_FAT_GEOMETRY_H
#define CNOR_FAT_GEOMETRY_H

#include "cnor/types/numeric.h"

/**
 * @brief Byte offsets relative to the beginning of a volume.
 */
struct cnor_fat_geometry
{
    /**
     * @brief Offset of the first checked allocation table.
     */
    cnor_uint64_t fat;
    /**
     * @brief Length of one allocation table in bytes.
     */
    cnor_uint64_t fat_bytes;
    /**
     * @brief Number of allocation table copies checked (one if mirroring is disabled).
     */
    cnor_uint32_t copies;
    /**
     * @brief Fixed FAT16 root directory offset (unused by FAT32).
     */
    cnor_uint64_t root;
    /**
     * @brief Number of fixed root directory entries, zero on FAT32.
     */
    cnor_uint32_t root_entries;
    /**
     * @brief First FAT32 root cluster, or zero for a fixed FAT16 root.
     */
    cnor_uint32_t root_cluster;
    /**
     * @brief First data-cluster offset.
     */
    cnor_uint64_t data;
    /**
     * @brief Number of data clusters.
     */
    cnor_uint32_t clusters;
    /**
     * @brief Data cluster size in bytes.
     */
    cnor_uint32_t cluster_bytes;
    /**
     * @brief Base-two logarithm of the cluster size in bytes.
     */
    cnor_uint32_t cluster_shift;
};
/**
 * @brief Alias for checked filesystem geometry.
 */
typedef struct cnor_fat_geometry cnor_fat_geometry_t;

#endif /* CNOR_FAT_GEOMETRY_H */
