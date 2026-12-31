/**
 * @file
 * @brief Byte-range adapter for block storage, using caller-provided sector scratch.
 */
#ifndef CNOR_FS_BLOCK_BYTES_H
#define CNOR_FS_BLOCK_BYTES_H

#include "cnor/fs/block.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Read an exact byte range across one or more logical blocks.
 * @param[in] block Serialized device.
 * @param[in] offset Byte offset.
 * @param[out] data Writable buffer of size bytes.
 * @param[in] size Requested bytes, zero accepted without I/O.
 * @param[out] scratch At least one logical block; disjoint from data and backing.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true on complete transfer; partial results possible on I/O failure.
 */
lh_bool_t
cnor_fs_block_bytes_read(const cnor_fs_block_t *block, lh_u64_t offset, lh_u8_t *data,
                         lh_usize_t size, lh_u8_t *scratch, lh_usize_t scratch_size);

/**
 * @brief Write exact byte range, preserving neighbors through read-modify-write.
 * Caller serializes the whole sequence and keeps the scratch buffer disjoint.
 * @param[in] block Writable serialized device.
 * @param[in] offset Byte offset.
 * @param[in] data Readable buffer of size bytes.
 * @param[in] size Requested bytes, zero accepted without I/O.
 * @param[out] scratch At least one logical block, disjoint from data and backing.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true on complete transfer; writes may be partial on I/O failure.
 */
lh_bool_t
cnor_fs_block_bytes_write(const cnor_fs_block_t *block, lh_u64_t offset, const lh_u8_t *data,
                          lh_usize_t size, lh_u8_t *scratch, lh_usize_t scratch_size);

/**
 * @brief Write zeros to an exact byte range, preserving its neighbors.
 * @param[in] block Writable serialized device.
 * @param[in] offset Byte offset.
 * @param[in] size Requested bytes, zero accepted without I/O.
 * @param[out] scratch At least one logical block, disjoint from the backing.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true on complete transfer; writes may be partial on I/O failure.
 */
lh_bool_t
cnor_fs_block_bytes_zero(const cnor_fs_block_t *block, lh_u64_t offset, lh_u64_t size,
                         lh_u8_t *scratch, lh_usize_t scratch_size);

#endif /* CNOR_FS_BLOCK_BYTES_H */
