/**
 * @file
 * @brief Normalized geometry of a validated FAT16 volume.
 */
#ifndef CNOR_FAT16_GEOMETRY_H
#define CNOR_FAT16_GEOMETRY_H
#include <stdint.h>

/**
 * @brief Byte offsets relative to the beginning of a volume.
 */
struct cnor_fat16_geometry
{
    /**
     * @brief Offset of the first allocation table.
     */
    uint64_t fat;
    /**
     * @brief Length of one allocation table in bytes.
     */
    uint32_t fat_bytes;
    /**
     * @brief Number of allocation table copies.
     */
    uint32_t copies;
    /**
     * @brief Fixed root directory offset.
     */
    uint64_t root;
    /**
     * @brief Number of root directory entries.
     */
    uint32_t root_entries;
    /**
     * @brief First data-cluster offset.
     */
    uint64_t data;
    /**
     * @brief Number of data clusters.
     */
    uint32_t clusters;
    /**
     * @brief Data cluster size in bytes.
     */
    uint32_t cluster_bytes;
    /**
     * @brief Base-two logarithm of the cluster size in bytes.
     */
    uint32_t cluster_shift;
};
/**
 * @brief Alias for checked filesystem geometry.
 */
typedef struct cnor_fat16_geometry cnor_fat16_geometry_t;
#endif
