/**
 * @file
 * @brief Validated synchronous block transfers independent of storage transport.
 */
#ifndef CNOR_FS_BLOCK_H
#define CNOR_FS_BLOCK_H

#include "cnor/fs/block/state.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief Native block capability identity.
 */
#ifndef CNOR_FS_BLOCK_CONTRACT
#    define CNOR_FS_BLOCK_CONTRACT "cnor.block"
#endif /* CNOR_FS_BLOCK_CONTRACT */
/**
 * @brief Native block interface version.
 */
#ifndef CNOR_FS_BLOCK_VERSION
#    define CNOR_FS_BLOCK_VERSION 1u
#endif /* CNOR_FS_BLOCK_VERSION */

/**
 * @brief Validate a power-of-two block size and compute its binary shift.
 * @param[in] bytes Logical block size in bytes.
 * @param[out] shift Writable shift count; unchanged on failure.
 * @return true for nonzero power-of-two geometry.
 */
lh_bool_t
cnor_fs_block_shift(lh_uint32_t bytes, lh_uint32_t *shift);

/**
 * @brief Query capacity without overflowing the 64-bit byte address space.
 * @param[in] block Borrowed provider descriptor.
 * @param[out] bytes Writable total byte capacity; unchanged on failure.
 * @return true for nonempty valid geometry and required reader.
 */
lh_bool_t
cnor_fs_block_capacity(const cnor_fs_block_t *block, lh_uint64_t *bytes);

/**
 * @brief Read a complete nonempty block range into a caller-owned buffer.
 * @param[in] block Borrowed serialized provider.
 * @param[in] first First logical block index.
 * @param[in] count Number of blocks.
 * @param[out] data Writable nonoverlapping buffer.
 * @param[in] size Accessible buffer size in bytes.
 * @return true on complete transfer; invalid requests never call the provider.
 */
lh_bool_t
cnor_fs_block_read(const cnor_fs_block_t *block, lh_uint64_t first, lh_size_t count,
                   lh_uint8_t *data, lh_size_t size);

/**
 * @brief Write a complete nonempty block range from a caller-owned buffer.
 * @param[in] block Borrowed writable serialized provider.
 * @param[in] first First logical block index.
 * @param[in] count Number of blocks.
 * @param[in] data Readable nonoverlapping source.
 * @param[in] size Accessible source size in bytes.
 * @return true on complete transfer; invalid requests never call the provider.
 */
lh_bool_t
cnor_fs_block_write(const cnor_fs_block_t *block, lh_uint64_t first, lh_size_t count,
                    const lh_uint8_t *data, lh_size_t size);

/**
 * @brief Request explicit provider flush.
 * @param[in] block Borrowed serialized provider.
 * @return true on success, false for invalid or unsupported operation.
 */
lh_bool_t
cnor_fs_block_flush(const cnor_fs_block_t *block);

#endif /* CNOR_FS_BLOCK_H */
