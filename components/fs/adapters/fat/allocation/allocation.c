/**
 * @file
 * @brief Ordered allocation-table updates with a maintained free-cluster count.
 */
#include "cnor/fs/fat/allocation.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/block.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Bytes of the allocation table examined at once.
 */
#ifndef CNOR_FS_FAT_ALLOCATION_CHUNK
#    define CNOR_FS_FAT_ALLOCATION_CHUNK 128u
#endif /* CNOR_FS_FAT_ALLOCATION_CHUNK */

/**
 * @brief Report the size of one allocation entry.
 * @param[in] volume Live volume.
 * @return Entry size in bytes.
 */
static lh_u32_t
entry_bytes(const cnor_fs_fat_t *volume)
{
    return volume->kind == CNOR_FS_FAT_KIND_32 ? CNOR_FS_FAT_FAT32_ENTRY_BYTES
                                               : CNOR_FS_FAT_FAT_ENTRY_BYTES;
}

lh_bool_t
cnor_fs_fat_allocation_set(const cnor_fs_fat_t *volume, lh_u32_t cluster, lh_u32_t value)
{
    if (!cnor_fs_fat_valid_cluster(volume, cluster))
    {
        return lh_bool_false;
    }
    lh_u32_t width = entry_bytes(volume);
    lh_u64_t offset = volume->geometry.fat + (lh_u64_t)cluster * width;
    for (lh_u32_t copy = 0; copy < volume->geometry.copies; ++copy)
    {
        lh_u8_t bytes[CNOR_FS_FAT_FAT32_ENTRY_BYTES];
        if (volume->kind == CNOR_FS_FAT_KIND_32)
        {
            /* The upper bits of an entry are reserved and must survive. */
            if (!cnor_fs_fat_read_bytes(volume, offset, bytes, width))
            {
                return lh_bool_false;
            }
            lh_u32_t reserved = cnor_fs_fat_dword(bytes) & ~CNOR_FS_FAT_FAT32_MASK;
            lh_bit_pack_le32(reserved | (value & CNOR_FS_FAT_FAT32_MASK), bytes);
        }
        else
        {
            lh_bit_pack_le16((lh_u16_t)value, bytes);
        }
        if (!cnor_fs_fat_write_bytes(volume, offset, bytes, width))
        {
            return lh_bool_false;
        }
        offset += volume->geometry.fat_bytes;
    }
    return lh_bool_true;
}

/**
 * @brief Find a free cluster, preferably behind a given one.
 * @param[in] volume Live volume.
 * @param[in] near Valid cluster to search from, or zero.
 * @param[out] cluster Free cluster.
 * @return true if one exists and all table copies agree on it.
 */
static lh_bool_t
find(const cnor_fs_fat_t *volume, lh_u32_t near, lh_u32_t *cluster)
{
    lh_u8_t bytes[CNOR_FS_FAT_ALLOCATION_CHUNK];
    lh_u32_t width = entry_bytes(volume);
    lh_u32_t end = CNOR_FS_FAT_FIRST_CLUSTER + volume->geometry.clusters;
    lh_u32_t current = near ? near : CNOR_FS_FAT_FIRST_CLUSTER;
    lh_u32_t remaining = volume->geometry.clusters;
    while (remaining)
    {
        lh_u32_t count = width == CNOR_FS_FAT_FAT32_ENTRY_BYTES
                             ? CNOR_FS_FAT_ALLOCATION_CHUNK / CNOR_FS_FAT_FAT32_ENTRY_BYTES
                             : CNOR_FS_FAT_ALLOCATION_CHUNK / CNOR_FS_FAT_FAT_ENTRY_BYTES;
        if (current == end)
        {
            current = CNOR_FS_FAT_FIRST_CLUSTER;
        }
        if (count > end - current)
        {
            count = end - current;
        }
        if (count > remaining)
        {
            count = remaining;
        }
        if (!cnor_fs_fat_read_bytes(volume, volume->geometry.fat + (lh_u64_t)current * width, bytes,
                                    count * width))
        {
            return lh_bool_false;
        }
        for (lh_u32_t i = 0; i < count; ++i)
        {
            const lh_u8_t *entry = bytes + i * width;
            lh_u32_t value = width == CNOR_FS_FAT_FAT32_ENTRY_BYTES
                                 ? cnor_fs_fat_dword(entry) & CNOR_FS_FAT_FAT32_MASK
                                 : cnor_fs_fat_word(entry);
            if (!value)
            {
                *cluster = current + i;
                return cnor_fs_fat_allocation(volume, *cluster, &value) && !value;
            }
        }
        current += count;
        remaining -= count;
    }
    return lh_bool_false;
}

/**
 * @brief Adjust the stored number of free clusters, if the volume keeps one.
 * @param[in] volume Live volume.
 * @param[in] count Number of changed clusters.
 * @param[in] released Whether they became free.
 *
 * The number is only advice for other systems, so a failure is not an error.
 */
static void
account(const cnor_fs_fat_t *volume, lh_u32_t count, lh_bool_t released)
{
    lh_u8_t bytes[sizeof(lh_u32_t)];
    if (!volume->geometry.free_count ||
        !cnor_fs_fat_read_bytes(volume, volume->geometry.free_count, bytes, sizeof(bytes)))
    {
        return;
    }
    lh_u32_t old = cnor_fs_fat_dword(bytes);
    lh_u32_t limit = volume->geometry.clusters;
    lh_u32_t updated = CNOR_FS_FAT_FREE_UNKNOWN;
    if (old <= limit && count <= (released ? limit - old : old))
    {
        updated = released ? old + count : old - count;
    }
    lh_bit_pack_le32(updated, bytes);
    (void)cnor_fs_fat_write_bytes(volume, volume->geometry.free_count, bytes, sizeof(bytes));
}

lh_bool_t
cnor_fs_fat_allocation_release(const cnor_fs_fat_t *volume, lh_u32_t first)
{
    lh_u32_t count = 0;
    lh_bool_t ok = lh_bool_true;
    while (ok && first != CNOR_FS_FAT_CHAIN_END)
    {
        lh_u32_t next;
        ok = cnor_fs_fat_next_cluster(volume, first, &next) &&
             cnor_fs_fat_allocation_set(volume, first, 0u);
        if (ok)
        {
            ++count;
            first = next;
        }
    }
    account(volume, count, lh_bool_true);
    return cnor_fs_block_flush(volume->block) && ok;
}

lh_bool_t
cnor_fs_fat_allocation_cut(const cnor_fs_fat_t *volume, lh_u32_t last, lh_u32_t first)
{
    return (!last || cnor_fs_fat_allocation_set(volume, last, CNOR_FS_FAT_CHAIN_END)) &&
           cnor_fs_fat_allocation_release(volume, first);
}

/**
 * @brief Allocate one zero-filled cluster that ends a chain.
 * @param[in] volume Live volume.
 * @param[in] near Cluster to search from, or zero.
 * @param[in] previous Cluster that shall refer to the new one, or zero.
 * @param[out] cluster New cluster.
 * @return true on success; on failure the cluster stays free if the medium permits.
 */
static lh_bool_t
claim(const cnor_fs_fat_t *volume, lh_u32_t near, lh_u32_t previous, lh_u32_t *cluster)
{
    if (!find(volume, near, cluster) ||
        !cnor_fs_fat_zero_bytes(volume, cnor_fs_fat_cluster_offset(volume, *cluster),
                                volume->geometry.cluster_bytes))
    {
        return lh_bool_false;
    }
    if (cnor_fs_fat_allocation_set(volume, *cluster, CNOR_FS_FAT_CHAIN_END) &&
        (!previous || cnor_fs_fat_allocation_set(volume, previous, *cluster)))
    {
        return lh_bool_true;
    }
    if (previous)
    {
        (void)cnor_fs_fat_allocation_set(volume, previous, CNOR_FS_FAT_CHAIN_END);
    }
    (void)cnor_fs_fat_allocation_set(volume, *cluster, 0u);
    return lh_bool_false;
}

lh_bool_t
cnor_fs_fat_allocation_append(const cnor_fs_fat_t *volume, lh_u32_t last, lh_u32_t count,
                              lh_u32_t *first)
{
    lh_u32_t head = 0;
    lh_u32_t tail = 0;
    if (!count || count > volume->geometry.clusters)
    {
        return lh_bool_false;
    }
    for (lh_u32_t i = 0; i < count; ++i)
    {
        lh_u32_t cluster;
        if (!claim(volume, tail ? tail : last, tail, &cluster))
        {
            if (head)
            {
                account(volume, i, lh_bool_false);
                (void)cnor_fs_fat_allocation_release(volume, head);
            }
            return lh_bool_false;
        }
        head = head ? head : cluster;
        tail = cluster;
    }
    account(volume, count, lh_bool_false);
    if (!cnor_fs_block_flush(volume->block) ||
        (last && !cnor_fs_fat_allocation_set(volume, last, head)))
    {
        (void)cnor_fs_fat_allocation_cut(volume, last, head);
        return lh_bool_false;
    }
    *first = head;
    return lh_bool_true;
}
