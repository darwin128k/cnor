/**
 * @file
 * @brief Bounded arbitrary byte ranges over exact logical block operations.
 */
#include "cnor/block/bytes.h"

/**
 * @brief Validate the entire byte request and sector scratch.
 * @param[in] block Borrowed device.
 * @param[in] offset First requested byte.
 * @param[in] data Borrowed buffer.
 * @param[in] size Requested byte count.
 * @param[in] scratch Borrowed sector scratch.
 * @param[in] scratch_size Accessible sector bytes.
 * @return true for an in-range request.
 */
static bool
valid(const cnor_block_t *block, uint64_t offset, const void *data, size_t size,
      const uint8_t *scratch, size_t scratch_size)
{
    uint64_t capacity;
    return cnor_block_capacity(block, &capacity) && offset <= capacity &&
           size <= capacity - offset &&
           (!size || (data && scratch && scratch_size >= block->geometry.bytes));
}

bool
cnor_block_bytes_read(const cnor_block_t *block, uint64_t offset, uint8_t *data, size_t size,
                      uint8_t *scratch, size_t scratch_size)
{
    if (!valid(block, offset, data, size, scratch, scratch_size))
    {
        return false;
    }
    size_t unit = block->geometry.bytes;
    uint32_t shift;
    if (!cnor_block_shift(block->geometry.bytes, &shift))
    {
        return false;
    }
    while (size)
    {
        uint64_t first = offset >> shift;
        size_t inside = (size_t)(offset & (unit - 1u));
        size_t take = unit - inside;
        if (take > size)
        {
            take = size;
        }
        if (!inside && take == unit)
        {
            if (!cnor_block_read(block, first, 1, data, take))
            {
                return false;
            }
        }
        else
        {
            if (!cnor_block_read(block, first, 1, scratch, scratch_size))
            {
                return false;
            }
            for (size_t i = 0; i < take; ++i)
            {
                data[i] = scratch[inside + i];
            }
        }
        offset += take;
        data += take;
        size -= take;
    }
    return true;
}

bool
cnor_block_bytes_write(const cnor_block_t *block, uint64_t offset, const uint8_t *data, size_t size,
                       uint8_t *scratch, size_t scratch_size)
{
    if (!valid(block, offset, data, size, scratch, scratch_size) || !block->write)
    {
        return false;
    }
    size_t unit = block->geometry.bytes;
    uint32_t shift;
    if (!cnor_block_shift(block->geometry.bytes, &shift))
    {
        return false;
    }
    while (size)
    {
        uint64_t first = offset >> shift;
        size_t inside = (size_t)(offset & (unit - 1u));
        size_t take = unit - inside;
        if (take > size)
        {
            take = size;
        }
        if (!inside && take == unit)
        {
            if (!cnor_block_write(block, first, 1, data, take))
            {
                return false;
            }
        }
        else
        {
            if (!cnor_block_read(block, first, 1, scratch, scratch_size))
            {
                return false;
            }
            for (size_t i = 0; i < take; ++i)
            {
                scratch[inside + i] = data[i];
            }
            if (!cnor_block_write(block, first, 1, scratch, scratch_size))
            {
                return false;
            }
        }
        offset += take;
        data += take;
        size -= take;
    }
    return true;
}
