/**
 * @file
 * @brief Fixed-length overwrite using the existing FAT chain and block byte contracts.
 */
#include "cnor/fs/fat/write.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/block/bytes.h"
#include "lh/math/range.h"
#include "lh/math/align.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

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
write_file(void *context, lh_uint32_t file, lh_uint64_t offset, const lh_uint8_t *data,
           lh_size_t size, lh_size_t *actual)
{
    cnor_fs_fat_t *volume = context;
    cnor_fs_fat_slot_t *slot = cnor_fs_fat_open_slot(volume, file);
    if (!slot || (slot->mode != CNOR_FS_WRITE && slot->mode != CNOR_FS_READ_WRITE) || !actual ||
        (!data && size) || !lh_math_range_u64(slot->size, offset, size))
    {
        return LH_FALSE;
    }
    if (!size)
    {
        *actual = 0;
        return LH_TRUE;
    }
    lh_uint32_t expected = ((slot->size - 1u) >> volume->geometry.cluster_shift) + 1u;
    lh_uint32_t count;
    lh_uint32_t cluster;
    if (!cnor_fs_fat_chain_length(volume, slot->first, expected, &count) ||
        !cnor_fs_fat_chain_seek(volume, slot->first, (lh_uint32_t)offset, &cluster))
    {
        return LH_FALSE;
    }
    lh_uint32_t within =
        (lh_uint32_t)lh_math_align_offset_u64(offset, volume->geometry.cluster_bytes);
    lh_size_t done = 0;
    while (done < size)
    {
        lh_uint32_t room = volume->geometry.cluster_bytes - within;
        lh_size_t chunk = room < size - done ? (lh_size_t)room : size - done;
        lh_uint64_t address = cnor_fs_fat_cluster_offset(volume, cluster) + within;
        if (!lh_math_range_u64(volume->length, address, chunk) ||
            !cnor_fs_block_bytes_write(volume->block, volume->base + address, data + done, chunk,
                                       volume->scratch, volume->scratch_size))
        {
            return LH_FALSE;
        }
        done += chunk;
        within = 0;
        if (done < size && (!cnor_fs_fat_next_cluster(volume, cluster, &cluster) ||
                            !cnor_fs_fat_valid_cluster(volume, cluster)))
        {
            return LH_FALSE;
        }
    }
    if (!cnor_fs_block_flush(volume->block))
    {
        return LH_FALSE;
    }
    *actual = done;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_fat_write_init(cnor_fs_fat_t *volume, cnor_fs_fat_kind_t kind, const cnor_fs_block_t *block,
                       lh_uint64_t base, lh_uint64_t length, cnor_fs_fat_slot_t *slots,
                       lh_size_t count, lh_uint8_t *scratch, lh_size_t scratch_size)
{
    lh_uint32_t shift;
    if (!block || !block->write || !block->flush ||
        !cnor_fs_block_shift(block->geometry.bytes, &shift))
    {
        return LH_FALSE;
    }
    lh_uint64_t mask = block->geometry.bytes - 1u;
    if ((base & mask) || (length & mask) ||
        !cnor_fs_fat_init(volume, kind, block, base, length, slots, count, scratch, scratch_size) ||
        (volume->length & mask))
    {
        return LH_FALSE;
    }
    volume->fs.write = write_file;
    return LH_TRUE;
}
