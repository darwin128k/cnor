/**
 * @file
 * @brief RAM disk with no allocation or hosted libc dependency.
 */
#include "adapters/storage/ramdisk/ramdisk.h"
#include "cnor/memory/bytes.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Read validated logical blocks from RAM.
 * @param[in,out] context Live RAM-disk provider.
 * @param[in] first First block index.
 * @param[in] count Validated block count.
 * @param[out] data Writable nonoverlapping destination.
 * @return true after all bytes are copied.
 */
static cnor_bool_t
read_blocks(void *context, cnor_uint64_t first, cnor_size_t count, cnor_uint8_t *data)
{
    cnor_ramdisk_t *disk = context;
    cnor_size_t offset = (cnor_size_t)first * disk->block.geometry.bytes;
    cnor_size_t size = count * disk->block.geometry.bytes;
    cnor_memory_bytes_copy(data, disk->data + offset, size);
    return CNOR_TRUE;
}

/**
 * @brief Write validated logical blocks to RAM.
 * @param[in,out] context Live writable RAM-disk provider.
 * @param[in] first First block index.
 * @param[in] count Validated block count.
 * @param[in] data Readable nonoverlapping source.
 * @return true after all bytes are copied.
 */
static cnor_bool_t
write_blocks(void *context, cnor_uint64_t first, cnor_size_t count, const cnor_uint8_t *data)
{
    cnor_ramdisk_t *disk = context;
    cnor_size_t offset = (cnor_size_t)first * disk->block.geometry.bytes;
    cnor_size_t size = count * disk->block.geometry.bytes;
    cnor_memory_bytes_copy(disk->data + offset, data, size);
    return CNOR_TRUE;
}

/**
 * @brief A RAM disk has no pending cached write or persistent-medium guarantee.
 * @param[in,out] context Live RAM-disk provider.
 * @return true for this synchronous volatile backend.
 */
static cnor_bool_t
flush(void *context)
{
    return context != CNOR_NULL;
}

cnor_bool_t
cnor_ramdisk_init(cnor_ramdisk_t *disk, cnor_uint8_t *data, cnor_size_t size,
                  cnor_uint32_t block_bytes, cnor_bool_t writable)
{
    if (!disk || !data || !size || !block_bytes || (block_bytes & (block_bytes - 1u)) ||
        size % block_bytes)
    {
        return CNOR_FALSE;
    }
    disk->data = data;
    disk->block.geometry.bytes = block_bytes;
    disk->block.geometry.count = size / block_bytes;
    disk->block.read = read_blocks;
    disk->block.write = writable ? write_blocks : CNOR_NULL;
    disk->block.flush = flush;
    disk->block.context = disk;
    return CNOR_TRUE;
}
