/**
 * @file
 * @brief RAM disk with no allocation or hosted libc dependency.
 */
#include "adapters/storage/ramdisk/ramdisk.h"
#include "lh/memory/bytes.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

/**
 * @brief Read validated logical blocks from RAM.
 * @param[in,out] context Live RAM-disk provider.
 * @param[in] first First block index.
 * @param[in] count Validated block count.
 * @param[out] data Writable nonoverlapping destination.
 * @return true after all bytes are copied.
 */
static lh_bool_t
read_blocks(void *context, lh_uint64_t first, lh_size_t count, lh_uint8_t *data)
{
    cnor_ramdisk_t *disk = context;
    lh_size_t offset = (lh_size_t)first * disk->block.geometry.bytes;
    lh_size_t size = count * disk->block.geometry.bytes;
    lh_memory_bytes_copy(data, disk->data + offset, size);
    return LH_TRUE;
}

/**
 * @brief Write validated logical blocks to RAM.
 * @param[in,out] context Live writable RAM-disk provider.
 * @param[in] first First block index.
 * @param[in] count Validated block count.
 * @param[in] data Readable nonoverlapping source.
 * @return true after all bytes are copied.
 */
static lh_bool_t
write_blocks(void *context, lh_uint64_t first, lh_size_t count, const lh_uint8_t *data)
{
    cnor_ramdisk_t *disk = context;
    lh_size_t offset = (lh_size_t)first * disk->block.geometry.bytes;
    lh_size_t size = count * disk->block.geometry.bytes;
    lh_memory_bytes_copy(disk->data + offset, data, size);
    return LH_TRUE;
}

/**
 * @brief A RAM disk has no pending cached write or persistent-medium guarantee.
 * @param[in,out] context Live RAM-disk provider.
 * @return true for this synchronous volatile backend.
 */
static lh_bool_t
flush(void *context)
{
    return context != LH_NULL;
}

lh_bool_t
cnor_ramdisk_init(cnor_ramdisk_t *disk, lh_uint8_t *data, lh_size_t size, lh_uint32_t block_bytes,
                  lh_bool_t writable)
{
    if (!disk || !data || !size || !block_bytes || (block_bytes & (block_bytes - 1u)) ||
        size % block_bytes)
    {
        return LH_FALSE;
    }
    disk->data = data;
    disk->block.geometry.bytes = block_bytes;
    disk->block.geometry.count = size / block_bytes;
    disk->block.read = read_blocks;
    disk->block.write = writable ? write_blocks : LH_NULL;
    disk->block.flush = flush;
    disk->block.context = disk;
    return LH_TRUE;
}
