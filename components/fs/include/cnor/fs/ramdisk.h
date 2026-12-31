/**
 * @file
 * @brief Volatile RAM-backed logical block provider.
 */
#ifndef CNOR_FS_RAMDISK_H
#define CNOR_FS_RAMDISK_H

#include "cnor/fs/block.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Caller-owned RAM disk; media bytes are not owned by the driver.
 */
struct cnor_fs_ramdisk
{
    /**
     * @brief Borrowed readable or writable backing storage.
     */
    lh_u8_t *data;
    /**
     * @brief Native provider descriptor with fixed geometry.
     */
    cnor_fs_block_t block;
};
/**
 * @brief Alias for a RAM-disk instance.
 */
typedef struct cnor_fs_ramdisk cnor_fs_ramdisk_t;

/**
 * @brief Bind a fresh volatile RAM disk without clearing its existing contents.
 * @param[out] disk Fresh stable provider state.
 * @param[in,out] data Borrowed byte storage kept alive while mounted.
 * @param[in] size Nonzero multiple of block_bytes.
 * @param[in] block_bytes Nonzero logical block size.
 * @param[in] writable Whether writes are allowed.
 * @return true on valid geometry.
 */
lh_bool_t
cnor_fs_ramdisk_init(cnor_fs_ramdisk_t *disk, lh_u8_t *data, lh_usize_t size, lh_u32_t block_bytes,
                     lh_bool_t writable);

#endif /* CNOR_FS_RAMDISK_H */
