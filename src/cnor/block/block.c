/**
 * @file
 * @brief Bounds-checked block provider operations.
 */
#include "cnor/block.h"

bool
cnor_block_shift(uint32_t bytes, uint32_t *shift)
{
    if (!bytes || (bytes & (bytes - 1u)) || !shift)
    {
        return false;
    }
    uint32_t value = 0;
    while (bytes > 1u)
    {
        bytes >>= 1u;
        ++value;
    }
    *shift = value;
    return true;
}

bool
cnor_block_capacity(const cnor_block_t *block, uint64_t *bytes)
{
    uint32_t shift;
    if (!block || !bytes || !block->read || !block->geometry.count ||
        !cnor_block_shift(block->geometry.bytes, &shift) ||
        block->geometry.count > (UINT64_MAX >> shift))
    {
        return false;
    }
    *bytes = block->geometry.count << shift;
    return true;
}

/**
 * @brief Validate range and accessible storage before native dispatch.
 * @param[in] block Borrowed provider.
 * @param[in] first First logical block.
 * @param[in] count Number of blocks.
 * @param[in] data Borrowed source or destination buffer.
 * @param[in] size Accessible extent in bytes.
 * @return true for a complete in-bounds transfer request.
 */
static bool
valid(const cnor_block_t *block, uint64_t first, size_t count, const void *data, size_t size)
{
    uint64_t capacity;
    return cnor_block_capacity(block, &capacity) && data && count &&
           first < block->geometry.count && count <= block->geometry.count - first &&
           count <= size / block->geometry.bytes;
}

bool
cnor_block_read(const cnor_block_t *block, uint64_t first, size_t count, uint8_t *data, size_t size)
{
    return valid(block, first, count, data, size) &&
           block->read(block->context, first, count, data);
}

bool
cnor_block_write(const cnor_block_t *block, uint64_t first, size_t count, const uint8_t *data,
                 size_t size)
{
    return valid(block, first, count, data, size) && block->write &&
           block->write(block->context, first, count, data);
}

bool
cnor_block_flush(const cnor_block_t *block)
{
    uint64_t bytes;
    return cnor_block_capacity(block, &bytes) && block->flush && block->flush(block->context);
}
