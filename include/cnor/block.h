/**
 * @file
 * @brief Validated synchronous block transfers independent of storage transport.
 */
#ifndef CNOR_BLOCK_H
#define CNOR_BLOCK_H
#include "cnor/block/state.h"

/**
 * @brief Native block capability identity.
 */
#ifndef CNOR_BLOCK_CONTRACT
#    define CNOR_BLOCK_CONTRACT "cnor.block"
#endif
/**
 * @brief Native block interface version.
 */
#ifndef CNOR_BLOCK_VERSION
#    define CNOR_BLOCK_VERSION 1u
#endif

/**
 * @brief Validate a power-of-two block size and compute its binary shift.
 * @param[in] bytes Logical block size in bytes.
 * @param[out] shift Writable shift count; unchanged on failure.
 * @return true for nonzero power-of-two geometry.
 */
bool
cnor_block_shift(uint32_t bytes, uint32_t *shift);

/**
 * @brief Query capacity without overflowing the 64-bit byte address space.
 * @param[in] block Borrowed provider descriptor.
 * @param[out] bytes Writable total byte capacity; unchanged on failure.
 * @return true for nonempty valid geometry and required reader.
 */
bool
cnor_block_capacity(const cnor_block_t *block, uint64_t *bytes);

/**
 * @brief Read a complete nonempty block range into a caller-owned buffer.
 * @param[in] block Borrowed serialized provider.
 * @param[in] first First logical block index.
 * @param[in] count Number of blocks.
 * @param[out] data Writable nonoverlapping buffer.
 * @param[in] size Accessible buffer size in bytes.
 * @return true on complete transfer; invalid requests never call the provider.
 */
bool
cnor_block_read(const cnor_block_t *block, uint64_t first, size_t count, uint8_t *data,
                size_t size);

/**
 * @brief Write a complete nonempty block range from a caller-owned buffer.
 * @param[in] block Borrowed writable serialized provider.
 * @param[in] first First logical block index.
 * @param[in] count Number of blocks.
 * @param[in] data Readable nonoverlapping source.
 * @param[in] size Accessible source size in bytes.
 * @return true on complete transfer; invalid requests never call the provider.
 */
bool
cnor_block_write(const cnor_block_t *block, uint64_t first, size_t count, const uint8_t *data,
                 size_t size);

/**
 * @brief Request explicit provider flush.
 * @param[in] block Borrowed serialized provider.
 * @return true on success, false for invalid or unsupported operation.
 */
bool
cnor_block_flush(const cnor_block_t *block);
#endif
