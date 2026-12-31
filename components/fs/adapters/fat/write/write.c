/**
 * @file
 * @brief Fixed-length overwrite using the existing FAT chain and block byte contracts.
 */
#include "cnor/fs/fat/write.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/block/bytes.h"
#include "lh/core/util/interval.h"
#include "lh/core/util/addr.h"
#include "lh/core/bit/ops.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Overwrite file data without modifying any filesystem metadata.
 * Preflight the complete exact chain and reject requests extending beyond EOF.
 * The source must not overlap media, scratch or provider state.
 * @param[in,out] context Live serialized writable volume.
 * @param[in] file Native cookie with write access.
 * @param[in] offset File byte offset.
 * @param[in] data Readable source.
 * @param[in] size Requested size in bytes.
 * @param[out] actual Number written on success; unchanged on failure.
 * @return true after the requested overwrite and flush, or an in-range empty request.
 */
static lh_bool_t
write_file(void *context, lh_u32_t file, lh_u64_t offset, const lh_u8_t *data, lh_usize_t size,
           lh_usize_t *actual)
{
    cnor_fs_fat_t *volume = context;
    cnor_fs_fat_slot_t *slot = cnor_fs_fat_open_slot(volume, file);
    if (!slot || (slot->mode != CNOR_FS_WRITE && slot->mode != CNOR_FS_READ_WRITE) || !actual ||
        (!data && size) || !lh_interval_ropen_contains_range_by_size(0u, slot->size, offset, size))
    {
        return lh_bool_false;
    }
    if (!size)
    {
        *actual = 0;
        return lh_bool_true;
    }
    lh_u32_t expected = ((slot->size - 1u) >> volume->geometry.cluster_shift) + 1u;
    lh_u32_t count;
    lh_u32_t cluster;
    if (!cnor_fs_fat_chain_length(volume, slot->first, expected, &count) ||
        !cnor_fs_fat_chain_seek(volume, slot->first, (lh_u32_t)offset, &cluster))
    {
        return lh_bool_false;
    }
    lh_u32_t within = (lh_u32_t)lh_addr_align_by_offset(offset, volume->geometry.cluster_bytes);
    lh_usize_t done = 0;
    while (done < size)
    {
        lh_u32_t room = volume->geometry.cluster_bytes - within;
        lh_usize_t chunk = room < size - done ? (lh_usize_t)room : size - done;
        lh_u64_t address = cnor_fs_fat_cluster_offset(volume, cluster) + within;
        if (!lh_interval_ropen_contains_range_by_size(0u, volume->length, address, chunk) ||
            !cnor_fs_block_bytes_write(volume->block, volume->base + address, data + done, chunk,
                                       volume->scratch, volume->scratch_size))
        {
            return lh_bool_false;
        }
        done += chunk;
        within = 0;
        if (done < size && (!cnor_fs_fat_next_cluster(volume, cluster, &cluster) ||
                            !cnor_fs_fat_valid_cluster(volume, cluster)))
        {
            return lh_bool_false;
        }
    }
    if (!cnor_fs_block_flush(volume->block))
    {
        return lh_bool_false;
    }
    *actual = done;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_fat_write_init(cnor_fs_fat_t *volume, cnor_fs_fat_kind_t kind, const cnor_fs_block_t *block,
                       lh_u64_t base, lh_u64_t length, cnor_fs_fat_slot_t *slots, lh_usize_t count,
                       lh_u8_t *scratch, lh_usize_t scratch_size)
{
    lh_u32_t shift;
    if (!block || !block->write || !block->flush ||
        !cnor_fs_block_shift(block->geometry.bytes, &shift))
    {
        return lh_bool_false;
    }
    lh_u64_t mask = block->geometry.bytes - 1u;
    if ((base & mask) || (length & mask) ||
        !cnor_fs_fat_init(volume, kind, block, base, length, slots, count, scratch, scratch_size) ||
        (volume->length & mask))
    {
        return lh_bool_false;
    }
    volume->fs.write = write_file;
    return lh_bool_true;
}
