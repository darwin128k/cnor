/**
 * @file
 * @brief FAT16 cluster addresses and exact finite chain validation.
 */
#include "adapters/storage/fat16/chain.h"
#include "adapters/storage/fat16/layout.h"
#include "adapters/storage/fat16/format.h"

bool
cnor_fat16_valid_cluster(const cnor_fat16_t *volume, uint16_t cluster)
{
    return cluster >= CNOR_FAT16_FIRST_CLUSTER && cluster <= CNOR_FAT16_LAST_CLUSTER &&
           (uint32_t)cluster - CNOR_FAT16_FIRST_CLUSTER < volume->geometry.clusters;
}

uint64_t
cnor_fat16_cluster_offset(const cnor_fat16_t *volume, uint16_t cluster)
{
    return volume->geometry.data +
           ((uint64_t)(cluster - CNOR_FAT16_FIRST_CLUSTER) << volume->geometry.cluster_shift);
}

bool
cnor_fat16_next_cluster(const cnor_fat16_t *volume, uint16_t cluster, uint16_t *next)
{
    uint8_t bytes[CNOR_FAT16_FAT_ENTRY_BYTES];
    if (!cnor_fat16_valid_cluster(volume, cluster))
    {
        return false;
    }
    uint64_t offset = volume->geometry.fat + (uint32_t)cluster * CNOR_FAT16_FAT_ENTRY_BYTES;
    if (!cnor_fat16_read_bytes(volume, offset, bytes, sizeof(bytes)))
    {
        return false;
    }
    uint16_t value = cnor_fat16_word(bytes);
    for (uint32_t copy = 1u; copy < volume->geometry.copies; ++copy)
    {
        offset += volume->geometry.fat_bytes;
        if (!cnor_fat16_read_bytes(volume, offset, bytes, sizeof(bytes)) ||
            cnor_fat16_word(bytes) != value)
        {
            return false;
        }
    }
    if (value < CNOR_FAT16_END_CLUSTER && !cnor_fat16_valid_cluster(volume, value))
    {
        return false;
    }
    *next = value;
    return true;
}

bool
cnor_fat16_chain_length(const cnor_fat16_t *volume, uint16_t first, uint32_t expected,
                        uint32_t *count)
{
    if (!cnor_fat16_valid_cluster(volume, first) || expected > volume->geometry.clusters)
    {
        return false;
    }
    uint32_t limit = expected ? expected : volume->geometry.clusters;
    uint16_t cluster = first;
    for (uint32_t i = 0; i < limit; ++i)
    {
        uint16_t next;
        if (!cnor_fat16_next_cluster(volume, cluster, &next))
        {
            return false;
        }
        if (next >= CNOR_FAT16_END_CLUSTER)
        {
            *count = i + 1u;
            return !expected || expected == *count;
        }
        cluster = next;
    }
    return false;
}
