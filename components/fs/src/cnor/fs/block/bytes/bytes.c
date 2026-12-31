/**
 * @file
 * @brief Bounded arbitrary byte ranges over exact logical block operations.
 */
#include "cnor/fs/block/bytes.h"
#include "lh/math/range.h"
#include "lh/math/align.h"
#include "lh/memory/bytes.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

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
static lh_bool_t
valid(const cnor_fs_block_t *block, lh_uint64_t offset, const void *data, lh_size_t size,
      const lh_uint8_t *scratch, lh_size_t scratch_size)
{
    lh_uint64_t capacity;
    return cnor_fs_block_capacity(block, &capacity) && lh_math_range_u64(capacity, offset, size) &&
           (!size || (data && scratch && scratch_size >= block->geometry.bytes));
}

lh_bool_t
cnor_fs_block_bytes_read(const cnor_fs_block_t *block, lh_uint64_t offset, lh_uint8_t *data,
                         lh_size_t size, lh_uint8_t *scratch, lh_size_t scratch_size)
{
    if (!valid(block, offset, data, size, scratch, scratch_size))
    {
        return LH_FALSE;
    }
    lh_size_t unit = block->geometry.bytes;
    lh_uint32_t shift;
    if (!cnor_fs_block_shift(block->geometry.bytes, &shift))
    {
        return LH_FALSE;
    }
    while (size)
    {
        lh_uint64_t first = offset >> shift;
        lh_size_t inside = (lh_size_t)lh_math_align_offset_u64(offset, unit);
        lh_size_t take = unit - inside;
        if (take > size)
        {
            take = size;
        }
        if (!inside && take == unit)
        {
            if (!cnor_fs_block_read(block, first, 1, data, take))
            {
                return LH_FALSE;
            }
        }
        else
        {
            if (!cnor_fs_block_read(block, first, 1, scratch, scratch_size))
            {
                return LH_FALSE;
            }
            lh_memory_bytes_copy(data, scratch + inside, take);
        }
        offset += take;
        data += take;
        size -= take;
    }
    return LH_TRUE;
}

lh_bool_t
cnor_fs_block_bytes_write(const cnor_fs_block_t *block, lh_uint64_t offset, const lh_uint8_t *data,
                          lh_size_t size, lh_uint8_t *scratch, lh_size_t scratch_size)
{
    if (!valid(block, offset, data, size, scratch, scratch_size) || !block->write)
    {
        return LH_FALSE;
    }
    lh_size_t unit = block->geometry.bytes;
    lh_uint32_t shift;
    if (!cnor_fs_block_shift(block->geometry.bytes, &shift))
    {
        return LH_FALSE;
    }
    while (size)
    {
        lh_uint64_t first = offset >> shift;
        lh_size_t inside = (lh_size_t)lh_math_align_offset_u64(offset, unit);
        lh_size_t take = unit - inside;
        if (take > size)
        {
            take = size;
        }
        if (!inside && take == unit)
        {
            if (!cnor_fs_block_write(block, first, 1, data, take))
            {
                return LH_FALSE;
            }
        }
        else
        {
            if (!cnor_fs_block_read(block, first, 1, scratch, scratch_size))
            {
                return LH_FALSE;
            }
            lh_memory_bytes_copy(scratch + inside, data, take);
            if (!cnor_fs_block_write(block, first, 1, scratch, scratch_size))
            {
                return LH_FALSE;
            }
        }
        offset += take;
        data += take;
        size -= take;
    }
    return LH_TRUE;
}
