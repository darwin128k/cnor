/**
 * @file
 * @brief FAT cluster addresses and exact finite chain validation.
 */
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/format.h"
#include "lh/numeric/fixed/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_fs_fat_valid_cluster(const cnor_fs_fat_t *volume, lh_uint32_t cluster)
{
    lh_uint32_t last = volume->kind == CNOR_FS_FAT_KIND_32 ? CNOR_FS_FAT_FAT32_LAST_CLUSTER
                                                           : CNOR_FS_FAT_LAST_CLUSTER;
    return cluster >= CNOR_FS_FAT_FIRST_CLUSTER && cluster <= last &&
           cluster - CNOR_FS_FAT_FIRST_CLUSTER < volume->geometry.clusters;
}

lh_uint64_t
cnor_fs_fat_cluster_offset(const cnor_fs_fat_t *volume, lh_uint32_t cluster)
{
    return volume->geometry.data +
           ((lh_uint64_t)(cluster - CNOR_FS_FAT_FIRST_CLUSTER) << volume->geometry.cluster_shift);
}

/**
 * @brief Decode the defined bits of an allocation entry.
 * @param[in] volume Live volume with validated variant.
 * @param[in] bytes Complete entry data.
 * @return Raw defined allocation value.
 */
static lh_uint32_t
allocation_value(const cnor_fs_fat_t *volume, const lh_uint8_t *bytes)
{
    return volume->kind == CNOR_FS_FAT_KIND_32 ? cnor_fs_fat_dword(bytes) & CNOR_FS_FAT_FAT32_MASK
                                               : cnor_fs_fat_word(bytes);
}

lh_bool_t
cnor_fs_fat_next_cluster(const cnor_fs_fat_t *volume, lh_uint32_t cluster, lh_uint32_t *next)
{
    lh_uint8_t bytes[CNOR_FS_FAT_FAT32_ENTRY_BYTES];
    if (!cnor_fs_fat_valid_cluster(volume, cluster))
    {
        return LH_FALSE;
    }
    lh_bool_t wide = volume->kind == CNOR_FS_FAT_KIND_32;
    lh_uint32_t width = wide ? CNOR_FS_FAT_FAT32_ENTRY_BYTES : CNOR_FS_FAT_FAT_ENTRY_BYTES;
    lh_uint32_t end = wide ? CNOR_FS_FAT_FAT32_END_CLUSTER : CNOR_FS_FAT_END_CLUSTER;
    lh_uint64_t offset = volume->geometry.fat + (lh_uint64_t)cluster * width;
    if (!cnor_fs_fat_read_bytes(volume, offset, bytes, width))
    {
        return LH_FALSE;
    }
    lh_uint32_t value = allocation_value(volume, bytes);
    for (lh_uint32_t copy = 1u; copy < volume->geometry.copies; ++copy)
    {
        offset += volume->geometry.fat_bytes;
        if (!cnor_fs_fat_read_bytes(volume, offset, bytes, width) ||
            allocation_value(volume, bytes) != value)
        {
            return LH_FALSE;
        }
    }
    if (value >= end)
    {
        *next = CNOR_FS_FAT_CHAIN_END;
        return LH_TRUE;
    }
    if (!cnor_fs_fat_valid_cluster(volume, value))
    {
        return LH_FALSE;
    }
    *next = value;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_fat_chain_length(const cnor_fs_fat_t *volume, lh_uint32_t first, lh_uint32_t expected,
                         lh_uint32_t *count)
{
    if (!cnor_fs_fat_valid_cluster(volume, first) || expected > volume->geometry.clusters)
    {
        return LH_FALSE;
    }
    lh_uint32_t limit = expected ? expected : volume->geometry.clusters;
    lh_uint32_t cluster = first;
    lh_uint32_t checkpoint = first;
    lh_uint32_t span = 0;
    lh_uint32_t power = 1u;
    for (lh_uint32_t i = 0; i < limit; ++i)
    {
        lh_uint32_t next;
        if (!cnor_fs_fat_next_cluster(volume, cluster, &next))
        {
            return LH_FALSE;
        }
        if (next == CNOR_FS_FAT_CHAIN_END)
        {
            *count = i + 1u;
            return !expected || expected == *count;
        }
        if (next == checkpoint)
        {
            return LH_FALSE;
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
    return LH_FALSE;
}

lh_bool_t
cnor_fs_fat_chain_seek(const cnor_fs_fat_t *volume, lh_uint32_t first, lh_uint32_t offset,
                       lh_uint32_t *cluster)
{
    lh_uint32_t skip = offset >> volume->geometry.cluster_shift;
    if (!cluster || !cnor_fs_fat_valid_cluster(volume, first) || skip >= volume->geometry.clusters)
    {
        return LH_FALSE;
    }
    while (skip--)
    {
        if (!cnor_fs_fat_next_cluster(volume, first, &first) ||
            !cnor_fs_fat_valid_cluster(volume, first))
        {
            return LH_FALSE;
        }
    }
    *cluster = first;
    return LH_TRUE;
}
