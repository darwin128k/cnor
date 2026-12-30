/**
 * @file
 * @brief Volatile RAM-backed logical block provider.
 */
#ifndef CNOR_RAMDISK_H
#define CNOR_RAMDISK_H

#include "cnor/block.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Caller-owned RAM disk; media bytes are not owned by the driver.
 */
struct cnor_ramdisk
{
    /**
     * @brief Borrowed readable or writable backing storage.
     */
    cnor_uint8_t *data;
    /**
     * @brief Native provider descriptor with fixed geometry.
     */
    cnor_block_t block;
};
/**
 * @brief Alias for a RAM-disk instance.
 */
typedef struct cnor_ramdisk cnor_ramdisk_t;

/**
 * @brief Bind a fresh volatile RAM disk without clearing its existing contents.
 * @param[out] disk Fresh stable provider state.
 * @param[in,out] data Borrowed byte storage kept alive while mounted.
 * @param[in] size Nonzero multiple of block_bytes.
 * @param[in] block_bytes Nonzero logical block size.
 * @param[in] writable Whether writes are allowed.
 * @return true on valid geometry.
 */
cnor_bool_t
cnor_ramdisk_init(cnor_ramdisk_t *disk, cnor_uint8_t *data, cnor_size_t size,
                  cnor_uint32_t block_bytes, cnor_bool_t writable);

#endif /* CNOR_RAMDISK_H */
