/**
 * @file
 * @brief FAT cluster addresses and exact finite chain validation.
 */
#include "adapters/storage/fat/chain.h"
#include "adapters/storage/fat/layout.h"
#include "adapters/storage/fat/format.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_fat_valid_cluster(const cnor_fat_t *volume, cnor_uint32_t cluster)
{
    cnor_uint32_t last =
        volume->kind == CNOR_FAT_KIND_32 ? CNOR_FAT_FAT32_LAST_CLUSTER : CNOR_FAT_LAST_CLUSTER;
    return cluster >= CNOR_FAT_FIRST_CLUSTER && cluster <= last &&
           cluster - CNOR_FAT_FIRST_CLUSTER < volume->geometry.clusters;
}

cnor_uint64_t
cnor_fat_cluster_offset(const cnor_fat_t *volume, cnor_uint32_t cluster)
{
    return volume->geometry.data +
           ((cnor_uint64_t)(cluster - CNOR_FAT_FIRST_CLUSTER) << volume->geometry.cluster_shift);
}

/**
 * @brief Decode the defined bits of an allocation entry.
 * @param[in] volume Live volume with validated variant.
 * @param[in] bytes Complete entry data.
 * @return Raw defined allocation value.
 */
static cnor_uint32_t
allocation_value(const cnor_fat_t *volume, const cnor_uint8_t *bytes)
{
    return volume->kind == CNOR_FAT_KIND_32 ? cnor_fat_dword(bytes) & CNOR_FAT_FAT32_MASK
                                            : cnor_fat_word(bytes);
}

cnor_bool_t
cnor_fat_next_cluster(const cnor_fat_t *volume, cnor_uint32_t cluster, cnor_uint32_t *next)
{
    cnor_uint8_t bytes[CNOR_FAT_FAT32_ENTRY_BYTES];
    if (!cnor_fat_valid_cluster(volume, cluster))
    {
        return CNOR_FALSE;
    }
    cnor_bool_t wide = volume->kind == CNOR_FAT_KIND_32;
    cnor_uint32_t width = wide ? CNOR_FAT_FAT32_ENTRY_BYTES : CNOR_FAT_FAT_ENTRY_BYTES;
    cnor_uint32_t end = wide ? CNOR_FAT_FAT32_END_CLUSTER : CNOR_FAT_END_CLUSTER;
    cnor_uint64_t offset = volume->geometry.fat + (cnor_uint64_t)cluster * width;
    if (!cnor_fat_read_bytes(volume, offset, bytes, width))
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t value = allocation_value(volume, bytes);
    for (cnor_uint32_t copy = 1u; copy < volume->geometry.copies; ++copy)
    {
        offset += volume->geometry.fat_bytes;
        if (!cnor_fat_read_bytes(volume, offset, bytes, width) ||
            allocation_value(volume, bytes) != value)
        {
            return CNOR_FALSE;
        }
    }
    if (value >= end)
    {
        *next = CNOR_FAT_CHAIN_END;
        return CNOR_TRUE;
    }
    if (!cnor_fat_valid_cluster(volume, value))
    {
        return CNOR_FALSE;
    }
    *next = value;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_fat_chain_length(const cnor_fat_t *volume, cnor_uint32_t first, cnor_uint32_t expected,
                      cnor_uint32_t *count)
{
    if (!cnor_fat_valid_cluster(volume, first) || expected > volume->geometry.clusters)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t limit = expected ? expected : volume->geometry.clusters;
    cnor_uint32_t cluster = first;
    cnor_uint32_t checkpoint = first;
    cnor_uint32_t span = 0;
    cnor_uint32_t power = 1u;
    for (cnor_uint32_t i = 0; i < limit; ++i)
    {
        cnor_uint32_t next;
        if (!cnor_fat_next_cluster(volume, cluster, &next))
        {
            return CNOR_FALSE;
        }
        if (next == CNOR_FAT_CHAIN_END)
        {
            *count = i + 1u;
            return !expected || expected == *count;
        }
        if (next == checkpoint)
        {
            return CNOR_FALSE;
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
    return CNOR_FALSE;
}

cnor_bool_t
cnor_fat_chain_seek(const cnor_fat_t *volume, cnor_uint32_t first, cnor_uint32_t offset,
                    cnor_uint32_t *cluster)
{
    cnor_uint32_t skip = offset >> volume->geometry.cluster_shift;
    if (!cluster || !cnor_fat_valid_cluster(volume, first) || skip >= volume->geometry.clusters)
    {
        return CNOR_FALSE;
    }
    while (skip--)
    {
        if (!cnor_fat_next_cluster(volume, first, &first) || !cnor_fat_valid_cluster(volume, first))
        {
            return CNOR_FALSE;
        }
    }
    *cluster = first;
    return CNOR_TRUE;
}
