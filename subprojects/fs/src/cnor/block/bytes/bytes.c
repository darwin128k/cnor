/**
 * @file
 * @brief Bounded arbitrary byte ranges over exact logical block operations.
 */
#include "cnor/block/bytes.h"
#include "cnor/math.h"
#include "cnor/memory/bytes.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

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
static cnor_bool_t
valid(const cnor_block_t *block, cnor_uint64_t offset, const void *data, cnor_size_t size,
      const cnor_uint8_t *scratch, cnor_size_t scratch_size)
{
    cnor_uint64_t capacity;
    return cnor_block_capacity(block, &capacity) && cnor_math_range_u64(capacity, offset, size) &&
           (!size || (data && scratch && scratch_size >= block->geometry.bytes));
}

cnor_bool_t
cnor_block_bytes_read(const cnor_block_t *block, cnor_uint64_t offset, cnor_uint8_t *data,
                      cnor_size_t size, cnor_uint8_t *scratch, cnor_size_t scratch_size)
{
    if (!valid(block, offset, data, size, scratch, scratch_size))
    {
        return CNOR_FALSE;
    }
    cnor_size_t unit = block->geometry.bytes;
    cnor_uint32_t shift;
    if (!cnor_block_shift(block->geometry.bytes, &shift))
    {
        return CNOR_FALSE;
    }
    while (size)
    {
        cnor_uint64_t first = offset >> shift;
        cnor_size_t inside = (cnor_size_t)(offset & (unit - 1u));
        cnor_size_t take = unit - inside;
        if (take > size)
        {
            take = size;
        }
        if (!inside && take == unit)
        {
            if (!cnor_block_read(block, first, 1, data, take))
            {
                return CNOR_FALSE;
            }
        }
        else
        {
            if (!cnor_block_read(block, first, 1, scratch, scratch_size))
            {
                return CNOR_FALSE;
            }
            cnor_memory_bytes_copy(data, scratch + inside, take);
        }
        offset += take;
        data += take;
        size -= take;
    }
    return CNOR_TRUE;
}

cnor_bool_t
cnor_block_bytes_write(const cnor_block_t *block, cnor_uint64_t offset, const cnor_uint8_t *data,
                       cnor_size_t size, cnor_uint8_t *scratch, cnor_size_t scratch_size)
{
    if (!valid(block, offset, data, size, scratch, scratch_size) || !block->write)
    {
        return CNOR_FALSE;
    }
    cnor_size_t unit = block->geometry.bytes;
    cnor_uint32_t shift;
    if (!cnor_block_shift(block->geometry.bytes, &shift))
    {
        return CNOR_FALSE;
    }
    while (size)
    {
        cnor_uint64_t first = offset >> shift;
        cnor_size_t inside = (cnor_size_t)(offset & (unit - 1u));
        cnor_size_t take = unit - inside;
        if (take > size)
        {
            take = size;
        }
        if (!inside && take == unit)
        {
            if (!cnor_block_write(block, first, 1, data, take))
            {
                return CNOR_FALSE;
            }
        }
        else
        {
            if (!cnor_block_read(block, first, 1, scratch, scratch_size))
            {
                return CNOR_FALSE;
            }
            cnor_memory_bytes_copy(scratch + inside, data, take);
            if (!cnor_block_write(block, first, 1, scratch, scratch_size))
            {
                return CNOR_FALSE;
            }
        }
        offset += take;
        data += take;
        size -= take;
    }
    return CNOR_TRUE;
}
