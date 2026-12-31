/**
 * @file
 * @brief Fixed-length overwrite using the existing FAT chain and block byte contracts.
 */
#include "adapters/storage/fat/write/write.h"
#include "adapters/storage/fat/chain.h"
#include "cnor/block/bytes.h"
#include "cnor/math.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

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
static cnor_bool_t
write_file(void *context, cnor_uint32_t file, cnor_uint64_t offset, const cnor_uint8_t *data,
           cnor_size_t size, cnor_size_t *actual)
{
    cnor_fat_t *volume = context;
    cnor_fat_slot_t *slot = cnor_fat_open_slot(volume, file);
    if (!slot || (slot->mode != CNOR_FS_WRITE && slot->mode != CNOR_FS_READ_WRITE) || !actual ||
        (!data && size) || !cnor_math_range_u64(slot->size, offset, size))
    {
        return CNOR_FALSE;
    }
    if (!size)
    {
        *actual = 0;
        return CNOR_TRUE;
    }
    cnor_uint32_t expected = ((slot->size - 1u) >> volume->geometry.cluster_shift) + 1u;
    cnor_uint32_t count;
    cnor_uint32_t cluster;
    if (!cnor_fat_chain_length(volume, slot->first, expected, &count) ||
        !cnor_fat_chain_seek(volume, slot->first, (cnor_uint32_t)offset, &cluster))
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t within = (cnor_uint32_t)offset & (volume->geometry.cluster_bytes - 1u);
    cnor_size_t done = 0;
    while (done < size)
    {
        cnor_uint32_t room = volume->geometry.cluster_bytes - within;
        cnor_size_t chunk = room < size - done ? (cnor_size_t)room : size - done;
        cnor_uint64_t address = cnor_fat_cluster_offset(volume, cluster) + within;
        if (!cnor_math_range_u64(volume->length, address, chunk) ||
            !cnor_block_bytes_write(volume->block, volume->base + address, data + done, chunk,
                                    volume->scratch, volume->scratch_size))
        {
            return CNOR_FALSE;
        }
        done += chunk;
        within = 0;
        if (done < size && (!cnor_fat_next_cluster(volume, cluster, &cluster) ||
                            !cnor_fat_valid_cluster(volume, cluster)))
        {
            return CNOR_FALSE;
        }
    }
    if (!cnor_block_flush(volume->block))
    {
        return CNOR_FALSE;
    }
    *actual = done;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_fat_write_init(cnor_fat_t *volume, cnor_fat_kind_t kind, const cnor_block_t *block,
                    cnor_uint64_t base, cnor_uint64_t length, cnor_fat_slot_t *slots,
                    cnor_size_t count, cnor_uint8_t *scratch, cnor_size_t scratch_size)
{
    cnor_uint32_t shift;
    if (!block || !block->write || !block->flush ||
        !cnor_block_shift(block->geometry.bytes, &shift))
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t mask = block->geometry.bytes - 1u;
    if ((base & mask) || (length & mask) ||
        !cnor_fat_init(volume, kind, block, base, length, slots, count, scratch, scratch_size) ||
        (volume->length & mask))
    {
        return CNOR_FALSE;
    }
    volume->fs.write = write_file;
    return CNOR_TRUE;
}
