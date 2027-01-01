/**
 * @file
 * @brief FAT cluster addresses and exact finite chain validation.
 */
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/format.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_fs_fat_valid_cluster(const cnor_fs_fat_t *volume, lh_u32_t cluster)
{
    lh_u32_t last = volume->kind == CNOR_FS_FAT_KIND_32 ? CNOR_FS_FAT_FAT32_LAST_CLUSTER
                                                        : CNOR_FS_FAT_LAST_CLUSTER;
    return cluster >= CNOR_FS_FAT_FIRST_CLUSTER && cluster <= last &&
           cluster - CNOR_FS_FAT_FIRST_CLUSTER < volume->geometry.clusters;
}

lh_u64_t
cnor_fs_fat_cluster_offset(const cnor_fs_fat_t *volume, lh_u32_t cluster)
{
    return volume->geometry.data +
           ((lh_u64_t)(cluster - CNOR_FS_FAT_FIRST_CLUSTER) << volume->geometry.cluster_shift);
}

/**
 * @brief Decode the defined bits of an allocation entry.
 * @param[in] volume Live volume with validated variant.
 * @param[in] bytes Complete entry data.
 * @return Raw defined allocation value.
 */
static lh_u32_t
allocation_value(const cnor_fs_fat_t *volume, const lh_u8_t *bytes)
{
    return volume->kind == CNOR_FS_FAT_KIND_32 ? cnor_fs_fat_dword(bytes) & CNOR_FS_FAT_FAT32_MASK
                                               : cnor_fs_fat_word(bytes);
}

lh_bool_t
cnor_fs_fat_allocation(const cnor_fs_fat_t *volume, lh_u32_t cluster, lh_u32_t *value)
{
    lh_u8_t bytes[CNOR_FS_FAT_FAT32_ENTRY_BYTES];
    if (!cnor_fs_fat_valid_cluster(volume, cluster))
    {
        return lh_bool_false;
    }
    lh_bool_t wide = volume->kind == CNOR_FS_FAT_KIND_32;
    lh_u32_t width = wide ? CNOR_FS_FAT_FAT32_ENTRY_BYTES : CNOR_FS_FAT_FAT_ENTRY_BYTES;
    lh_u64_t offset = volume->geometry.fat + (lh_u64_t)cluster * width;
    if (!cnor_fs_fat_read_bytes(volume, offset, bytes, width))
    {
        return lh_bool_false;
    }
    lh_u32_t first = allocation_value(volume, bytes);
    for (lh_u32_t copy = 1u; copy < volume->geometry.copies; ++copy)
    {
        offset += volume->geometry.fat_bytes;
        if (!cnor_fs_fat_read_bytes(volume, offset, bytes, width) ||
            allocation_value(volume, bytes) != first)
        {
            return lh_bool_false;
        }
    }
    *value = first;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_fat_next_cluster(const cnor_fs_fat_t *volume, lh_u32_t cluster, lh_u32_t *next)
{
    lh_u32_t end = volume->kind == CNOR_FS_FAT_KIND_32 ? CNOR_FS_FAT_FAT32_END_CLUSTER
                                                       : CNOR_FS_FAT_END_CLUSTER;
    lh_u32_t value;
    if (!cnor_fs_fat_allocation(volume, cluster, &value))
    {
        return lh_bool_false;
    }
    if (value >= end)
    {
        *next = CNOR_FS_FAT_CHAIN_END;
        return lh_bool_true;
    }
    if (!cnor_fs_fat_valid_cluster(volume, value))
    {
        return lh_bool_false;
    }
    *next = value;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_fat_chain_length(const cnor_fs_fat_t *volume, lh_u32_t first, lh_u32_t expected,
                         lh_u32_t *count)
{
    if (!cnor_fs_fat_valid_cluster(volume, first) || expected > volume->geometry.clusters)
    {
        return lh_bool_false;
    }
    lh_u32_t limit = expected ? expected : volume->geometry.clusters;
    lh_u32_t cluster = first;
    lh_u32_t checkpoint = first;
    lh_u32_t span = 0;
    lh_u32_t power = 1u;
    for (lh_u32_t i = 0; i < limit; ++i)
    {
        lh_u32_t next;
        if (!cnor_fs_fat_next_cluster(volume, cluster, &next))
        {
            return lh_bool_false;
        }
        if (next == CNOR_FS_FAT_CHAIN_END)
        {
            *count = i + 1u;
            return !expected || expected == *count;
        }
        if (next == checkpoint)
        {
            return lh_bool_false;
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
    return lh_bool_false;
}

lh_bool_t
cnor_fs_fat_chain_seek(const cnor_fs_fat_t *volume, lh_u32_t first, lh_u32_t offset,
                       lh_u32_t *cluster)
{
    lh_u32_t skip = offset >> volume->geometry.cluster_shift;
    if (!cluster || !cnor_fs_fat_valid_cluster(volume, first) || skip >= volume->geometry.clusters)
    {
        return lh_bool_false;
    }
    while (skip--)
    {
        if (!cnor_fs_fat_next_cluster(volume, first, &first) ||
            !cnor_fs_fat_valid_cluster(volume, first))
        {
            return lh_bool_false;
        }
    }
    *cluster = first;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_fat_chain_resume(const cnor_fs_fat_t *volume, cnor_fs_fat_slot_t *slot, lh_u32_t offset,
                         lh_u32_t *cluster)
{
    lh_u32_t place = offset >> volume->geometry.cluster_shift;
    lh_bool_t ahead = slot->cluster && place >= slot->place;
    lh_u32_t skipped = ahead ? slot->place << volume->geometry.cluster_shift : 0u;
    if (!cnor_fs_fat_chain_seek(volume, ahead ? slot->cluster : slot->first, offset - skipped,
                                cluster))
    {
        return lh_bool_false;
    }
    slot->cluster = *cluster;
    slot->place = place;
    return lh_bool_true;
}
