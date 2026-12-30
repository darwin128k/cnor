/**
 * @file
 * @brief Fixed-length overwrite using the existing FAT chain and block byte contracts.
 */
#include "adapters/storage/fat/write/write.h"
#include "adapters/storage/fat/chain.h"
#include "cnor/block/bytes.h"
#include "cnor/math.h"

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
static bool
write_file(void *context, uint32_t file, uint64_t offset, const uint8_t *data, size_t size,
           size_t *actual)
{
    cnor_fat_t *volume = context;
    cnor_fat_slot_t *slot = cnor_fat_open_slot(volume, file);
    if (!slot || (slot->mode != CNOR_FS_WRITE && slot->mode != CNOR_FS_READ_WRITE) || !actual ||
        (!data && size) || !cnor_math_range_u64(slot->size, offset, size))
    {
        return false;
    }
    if (!size)
    {
        *actual = 0;
        return true;
    }
    uint32_t expected = ((slot->size - 1u) >> volume->geometry.cluster_shift) + 1u;
    uint32_t count;
    uint32_t cluster;
    if (!cnor_fat_chain_length(volume, slot->first, expected, &count) ||
        !cnor_fat_chain_seek(volume, slot->first, (uint32_t)offset, &cluster))
    {
        return false;
    }
    uint32_t within = (uint32_t)offset & (volume->geometry.cluster_bytes - 1u);
    size_t done = 0;
    while (done < size)
    {
        uint32_t room = volume->geometry.cluster_bytes - within;
        size_t chunk = room < size - done ? (size_t)room : size - done;
        uint64_t address = cnor_fat_cluster_offset(volume, cluster) + within;
        if (!cnor_math_range_u64(volume->length, address, chunk) ||
            !cnor_block_bytes_write(volume->block, volume->base + address, data + done, chunk,
                                    volume->scratch, volume->scratch_size))
        {
            return false;
        }
        done += chunk;
        within = 0;
        if (done < size && (!cnor_fat_next_cluster(volume, cluster, &cluster) ||
                            !cnor_fat_valid_cluster(volume, cluster)))
        {
            return false;
        }
    }
    if (!cnor_block_flush(volume->block))
    {
        return false;
    }
    *actual = done;
    return true;
}

bool
cnor_fat_write_init(cnor_fat_t *volume, cnor_fat_kind_t kind, const cnor_block_t *block,
                    uint64_t base, uint64_t length, cnor_fat_slot_t *slots, size_t count,
                    uint8_t *scratch, size_t scratch_size)
{
    uint32_t shift;
    if (!block || !block->write || !block->flush ||
        !cnor_block_shift(block->geometry.bytes, &shift))
    {
        return false;
    }
    uint64_t mask = block->geometry.bytes - 1u;
    if ((base & mask) || (length & mask) ||
        !cnor_fat_init(volume, kind, block, base, length, slots, count, scratch, scratch_size) ||
        (volume->length & mask))
    {
        return false;
    }
    volume->fs.write = write_file;
    return true;
}
