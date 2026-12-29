/**
 * @file
 * @brief Byte-range adapter for block storage, using caller-provided sector scratch.
 */
#ifndef CNOR_BLOCK_BYTES_H
#define CNOR_BLOCK_BYTES_H
#include "cnor/block.h"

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
bool
cnor_block_bytes_read(const cnor_block_t *block, uint64_t offset, uint8_t *data, size_t size,
                      uint8_t *scratch, size_t scratch_size);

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
bool
cnor_block_bytes_write(const cnor_block_t *block, uint64_t offset, const uint8_t *data, size_t size,
                       uint8_t *scratch, size_t scratch_size);
#endif
