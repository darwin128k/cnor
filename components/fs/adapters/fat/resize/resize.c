/**
 * @file
 * @brief File length changes that keep foreign data out of reach at every step.
 */
#include "cnor/fs/fat/resize.h"
#include "cnor/fs/fat/allocation.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/stamp.h"
#include "cnor/fs/block.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Compute how many clusters a file occupies.
 * @param[in] volume Live volume.
 * @param[in] size File length in bytes.
 * @return Number of clusters, zero for an empty file.
 */
static lh_u32_t
occupied(const cnor_fs_fat_t *volume, lh_u32_t size)
{
    return size ? ((size - 1u) >> volume->geometry.cluster_shift) + 1u : 0u;
}

/**
 * @brief Store the first cluster and the length of an open file in its record.
 * @param[in] volume Live volume.
 * @param[in,out] slot Open file, updated only together with the medium.
 * @param[in] first First cluster, zero for an empty file.
 * @param[in] size New length in bytes.
 * @return true after a flushed update; everything written before is flushed first.
 */
static lh_bool_t
store(const cnor_fs_fat_t *volume, cnor_fs_fat_slot_t *slot, lh_u32_t first, lh_u32_t size)
{
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    if (!cnor_fs_block_flush(volume->block) ||
        !cnor_fs_fat_read_bytes(volume, slot->record, record, sizeof(record)))
    {
        return lh_bool_false;
    }
    lh_bit_pack_le16((lh_u16_t)(first >> (CNOR_FS_FAT_BYTE_SHIFT * sizeof(lh_u16_t))),
                     record + CNOR_FS_FAT_HIGH_OFFSET);
    lh_bit_pack_le16((lh_u16_t)first, record + CNOR_FS_FAT_LOW_OFFSET);
    lh_bit_pack_le32(size, record + CNOR_FS_FAT_SIZE_OFFSET);
    (void)cnor_fs_fat_stamp_written(volume, record);
    if (!cnor_fs_fat_write_bytes(volume, slot->record, record, sizeof(record)) ||
        !cnor_fs_block_flush(volume->block))
    {
        return lh_bool_false;
    }
    slot->modified = lh_bool_false;
    slot->verified = lh_bool_false;
    slot->cluster = 0;
    slot->first = first;
    slot->size = size;
    return lh_bool_true;
}

/**
 * @brief Extend a file by zero bytes.
 * @param[in] volume Live volume.
 * @param[in,out] slot Open file with a verified chain.
 * @param[in] size New length, larger than the current one.
 * @return true once the longer file is stored.
 */
static lh_bool_t
grow(const cnor_fs_fat_t *volume, cnor_fs_fat_slot_t *slot, lh_u32_t size)
{
    lh_u32_t old = occupied(volume, slot->size);
    lh_u32_t count = occupied(volume, size) - old;
    lh_u32_t last = 0;
    lh_u32_t added = 0;
    if (count > volume->geometry.clusters)
    {
        return lh_bool_false;
    }
    if (old)
    {
        /* The unused end of the last cluster holds whatever was there before. */
        lh_u32_t mask = volume->geometry.cluster_bytes - 1u;
        lh_u32_t within = ((slot->size - 1u) & mask) + 1u;
        if (!cnor_fs_fat_chain_seek(volume, slot->first, slot->size - 1u, &last) ||
            !cnor_fs_fat_zero_bytes(volume, cnor_fs_fat_cluster_offset(volume, last) + within,
                                    volume->geometry.cluster_bytes - within))
        {
            return lh_bool_false;
        }
    }
    if (count && !cnor_fs_fat_allocation_append(volume, last, count, &added))
    {
        return lh_bool_false;
    }
    if (store(volume, slot, old ? slot->first : added, size))
    {
        return lh_bool_true;
    }
    if (count)
    {
        (void)cnor_fs_fat_allocation_cut(volume, last, added);
    }
    return lh_bool_false;
}

/**
 * @brief Shorten a file and release what it no longer needs.
 * @param[in] volume Live volume.
 * @param[in,out] slot Open file with a verified chain.
 * @param[in] size New length, smaller than the current one.
 * @return true once the shorter file is stored and its clusters are free.
 */
static lh_bool_t
shrink(const cnor_fs_fat_t *volume, cnor_fs_fat_slot_t *slot, lh_u32_t size)
{
    lh_u32_t last = 0;
    lh_u32_t surplus = slot->first;
    if (size && (!cnor_fs_fat_chain_seek(volume, slot->first, size - 1u, &last) ||
                 !cnor_fs_fat_next_cluster(volume, last, &surplus)))
    {
        return lh_bool_false;
    }
    return store(volume, slot, size ? slot->first : 0u, size) &&
           (surplus == CNOR_FS_FAT_CHAIN_END || cnor_fs_fat_allocation_cut(volume, last, surplus));
}

/**
 * @brief Set the length of an open file.
 * @param[in,out] context Live serialized writable volume.
 * @param[in] file Native cookie with write access.
 * @param[in] size New length in bytes.
 * @return true once the new length is stored.
 */
static lh_bool_t
resize_file(void *context, lh_u32_t file, lh_u64_t size)
{
    cnor_fs_fat_t *volume = context;
    cnor_fs_fat_slot_t *slot = cnor_fs_fat_open_slot(volume, file);
    if (!slot || (slot->mode != CNOR_FS_WRITE && slot->mode != CNOR_FS_READ_WRITE) ||
        size > LH_U32_T_MAX)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < volume->count; ++i)
    {
        const cnor_fs_fat_slot_t *other = &volume->slots[i];
        if (other != slot && other->open && other->record == slot->record)
        {
            return lh_bool_false;
        }
    }
    lh_u32_t count;
    if (slot->size &&
        !cnor_fs_fat_chain_length(volume, slot->first, occupied(volume, slot->size), &count))
    {
        return lh_bool_false;
    }
    if (size == slot->size)
    {
        return lh_bool_true;
    }
    return size > slot->size ? grow(volume, slot, (lh_u32_t)size)
                             : shrink(volume, slot, (lh_u32_t)size);
}

lh_bool_t
cnor_fs_fat_resize_enable(cnor_fs_fat_t *volume)
{
    if (!volume || !volume->fs.write)
    {
        return lh_bool_false;
    }
    volume->fs.resize = resize_file;
    return lh_bool_true;
}
