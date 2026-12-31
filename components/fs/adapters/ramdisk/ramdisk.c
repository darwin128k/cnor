/**
 * @file
 * @brief RAM disk with no allocation or hosted libc dependency.
 */
#include "lh/core/math/ops.h"
#include "cnor/fs/ramdisk.h"
#include "lh/core/memory/std.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Read validated logical blocks from RAM.
 * @param[in,out] context Live RAM-disk provider.
 * @param[in] first First block index.
 * @param[in] count Validated block count.
 * @param[out] data Writable nonoverlapping destination.
 * @return true after all bytes are copied.
 */
static lh_bool_t
read_blocks(void *context, lh_u64_t first, lh_usize_t count, lh_u8_t *data)
{
    cnor_fs_ramdisk_t *disk = context;
    lh_usize_t offset = (lh_usize_t)first * disk->block.geometry.bytes;
    lh_usize_t size = count * disk->block.geometry.bytes;
    lh_memory_std_copy(data, disk->data + offset, size);
    return lh_bool_true;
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
write_blocks(void *context, lh_u64_t first, lh_usize_t count, const lh_u8_t *data)
{
    cnor_fs_ramdisk_t *disk = context;
    lh_usize_t offset = (lh_usize_t)first * disk->block.geometry.bytes;
    lh_usize_t size = count * disk->block.geometry.bytes;
    lh_memory_std_copy(disk->data + offset, data, size);
    return lh_bool_true;
}

/**
 * @brief A RAM disk has no pending cached write or persistent-medium guarantee.
 * @param[in,out] context Live RAM-disk provider.
 * @return true for this synchronous volatile backend.
 */
static lh_bool_t
flush(void *context)
{
    return context != lh_null;
}

lh_bool_t
cnor_fs_ramdisk_init(cnor_fs_ramdisk_t *disk, lh_u8_t *data, lh_usize_t size, lh_u32_t block_bytes,
                     lh_bool_t writable)
{
    if (!disk || !data || !size || !lh_math_is_power_of_two(block_bytes) || size % block_bytes)
    {
        return lh_bool_false;
    }
    disk->data = data;
    disk->block.geometry.bytes = block_bytes;
    disk->block.geometry.count = size / block_bytes;
    disk->block.read = read_blocks;
    disk->block.write = writable ? write_blocks : lh_null;
    disk->block.flush = flush;
    disk->block.context = disk;
    return lh_bool_true;
}
