/**
 * @file
 * @brief RAM disk with no allocation or hosted libc dependency.
 */
#include "adapters/storage/ramdisk/ramdisk.h"

/**
 * @brief Read validated logical blocks from RAM.
 * @param[in,out] context Live RAM-disk provider.
 * @param[in] first First block index.
 * @param[in] count Validated block count.
 * @param[out] data Writable nonoverlapping destination.
 * @return true after all bytes are copied.
 */
static bool
read_blocks(void *context, uint64_t first, size_t count, uint8_t *data)
{
    cnor_ramdisk_t *disk = context;
    size_t offset = (size_t)first * disk->block.geometry.bytes;
    size_t size = count * disk->block.geometry.bytes;
    for (size_t i = 0; i < size; ++i)
    {
        data[i] = disk->data[offset + i];
    }
    return true;
}

/**
 * @brief Write validated logical blocks to RAM.
 * @param[in,out] context Live writable RAM-disk provider.
 * @param[in] first First block index.
 * @param[in] count Validated block count.
 * @param[in] data Readable nonoverlapping source.
 * @return true after all bytes are copied.
 */
static bool
write_blocks(void *context, uint64_t first, size_t count, const uint8_t *data)
{
    cnor_ramdisk_t *disk = context;
    size_t offset = (size_t)first * disk->block.geometry.bytes;
    size_t size = count * disk->block.geometry.bytes;
    for (size_t i = 0; i < size; ++i)
    {
        disk->data[offset + i] = data[i];
    }
    return true;
}

/**
 * @brief A RAM disk has no pending cached write or persistent-medium guarantee.
 * @param[in,out] context Live RAM-disk provider.
 * @return true for this synchronous volatile backend.
 */
static bool
flush(void *context)
{
    return context != NULL;
}

bool
cnor_ramdisk_init(cnor_ramdisk_t *disk, uint8_t *data, size_t size, uint32_t block_bytes,
                  bool writable)
{
    if (!disk || !data || !size || !block_bytes || (block_bytes & (block_bytes - 1u)) ||
        size % block_bytes)
    {
        return false;
    }
    disk->data = data;
    disk->block.geometry.bytes = block_bytes;
    disk->block.geometry.count = size / block_bytes;
    disk->block.read = read_blocks;
    disk->block.write = writable ? write_blocks : NULL;
    disk->block.flush = flush;
    disk->block.context = disk;
    return true;
}
