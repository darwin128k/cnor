/**
 * @file
 * @brief FAT cluster addresses and exact finite chain validation.
 */
#include "adapters/storage/fat/chain.h"
#include "adapters/storage/fat/layout.h"
#include "adapters/storage/fat/format.h"

bool
cnor_fat_valid_cluster(const cnor_fat_t *volume, uint32_t cluster)
{
    uint32_t last =
        volume->kind == CNOR_FAT_KIND_32 ? CNOR_FAT_FAT32_LAST_CLUSTER : CNOR_FAT_LAST_CLUSTER;
    return cluster >= CNOR_FAT_FIRST_CLUSTER && cluster <= last &&
           cluster - CNOR_FAT_FIRST_CLUSTER < volume->geometry.clusters;
}

uint64_t
cnor_fat_cluster_offset(const cnor_fat_t *volume, uint32_t cluster)
{
    return volume->geometry.data +
           ((uint64_t)(cluster - CNOR_FAT_FIRST_CLUSTER) << volume->geometry.cluster_shift);
}

/**
 * @brief Decode the defined bits of an allocation entry.
 * @param[in] volume Live volume with validated variant.
 * @param[in] bytes Complete entry data.
 * @return Raw defined allocation value.
 */
static uint32_t
allocation_value(const cnor_fat_t *volume, const uint8_t *bytes)
{
    return volume->kind == CNOR_FAT_KIND_32 ? cnor_fat_dword(bytes) & CNOR_FAT_FAT32_MASK
                                            : cnor_fat_word(bytes);
}

bool
cnor_fat_next_cluster(const cnor_fat_t *volume, uint32_t cluster, uint32_t *next)
{
    uint8_t bytes[CNOR_FAT_FAT32_ENTRY_BYTES];
    if (!cnor_fat_valid_cluster(volume, cluster))
    {
        return false;
    }
    bool wide = volume->kind == CNOR_FAT_KIND_32;
    uint32_t width = wide ? CNOR_FAT_FAT32_ENTRY_BYTES : CNOR_FAT_FAT_ENTRY_BYTES;
    uint32_t end = wide ? CNOR_FAT_FAT32_END_CLUSTER : CNOR_FAT_END_CLUSTER;
    uint64_t offset = volume->geometry.fat + (uint64_t)cluster * width;
    if (!cnor_fat_read_bytes(volume, offset, bytes, width))
    {
        return false;
    }
    uint32_t value = allocation_value(volume, bytes);
    for (uint32_t copy = 1u; copy < volume->geometry.copies; ++copy)
    {
        offset += volume->geometry.fat_bytes;
        if (!cnor_fat_read_bytes(volume, offset, bytes, width) ||
            allocation_value(volume, bytes) != value)
        {
            return false;
        }
    }
    if (value >= end)
    {
        *next = CNOR_FAT_CHAIN_END;
        return true;
    }
    if (!cnor_fat_valid_cluster(volume, value))
    {
        return false;
    }
    *next = value;
    return true;
}

bool
cnor_fat_chain_length(const cnor_fat_t *volume, uint32_t first, uint32_t expected, uint32_t *count)
{
    if (!cnor_fat_valid_cluster(volume, first) || expected > volume->geometry.clusters)
    {
        return false;
    }
    uint32_t limit = expected ? expected : volume->geometry.clusters;
    uint32_t cluster = first;
    uint32_t checkpoint = first;
    uint32_t span = 0;
    uint32_t power = 1u;
    for (uint32_t i = 0; i < limit; ++i)
    {
        uint32_t next;
        if (!cnor_fat_next_cluster(volume, cluster, &next))
        {
            return false;
        }
        if (next == CNOR_FAT_CHAIN_END)
        {
            *count = i + 1u;
            return !expected || expected == *count;
        }
        if (next == checkpoint)
        {
            return false;
        }
        /* Brent's cycle detection uses no extra reads or cluster storage. */
        ++span;
        if (span == power)
        {
            checkpoint = next;
            power *= 2u;
            span = 0;
        }
        cluster = next;
    }
    return false;
}

bool
cnor_fat_chain_seek(const cnor_fat_t *volume, uint32_t first, uint32_t offset, uint32_t *cluster)
{
    uint32_t skip = offset >> volume->geometry.cluster_shift;
    if (!cluster || !cnor_fat_valid_cluster(volume, first) || skip >= volume->geometry.clusters)
    {
        return false;
    }
    while (skip--)
    {
        if (!cnor_fat_next_cluster(volume, first, &first) || !cnor_fat_valid_cluster(volume, first))
        {
            return false;
        }
    }
    *cluster = first;
    return true;
}
