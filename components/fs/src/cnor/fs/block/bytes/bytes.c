/**
 * @file
 * @brief Bounded arbitrary byte ranges over exact logical block operations.
 */
#include "cnor/fs/block/bytes.h"
#include "lh/core/util/interval.h"
#include "lh/core/util/addr.h"
#include "lh/core/bit/ops.h"
#include "lh/core/memory/std.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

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
valid(const cnor_fs_block_t *block, lh_u64_t offset, const void *data, lh_usize_t size,
      const lh_u8_t *scratch, lh_usize_t scratch_size)
{
    lh_u64_t capacity;
    return cnor_fs_block_capacity(block, &capacity) &&
           lh_interval_ropen_contains_range_by_size(0u, capacity, offset, size) &&
           (!size || (data && scratch && scratch_size >= block->geometry.bytes));
}

lh_bool_t
cnor_fs_block_bytes_read(const cnor_fs_block_t *block, lh_u64_t offset, lh_u8_t *data,
                         lh_usize_t size, lh_u8_t *scratch, lh_usize_t scratch_size)
{
    if (!valid(block, offset, data, size, scratch, scratch_size))
    {
        return lh_bool_false;
    }
    lh_usize_t unit = block->geometry.bytes;
    lh_u32_t shift;
    if (!cnor_fs_block_shift(block->geometry.bytes, &shift))
    {
        return lh_bool_false;
    }
    while (size)
    {
        lh_u64_t first = offset >> shift;
        lh_usize_t inside = (lh_usize_t)lh_addr_align_by_offset(offset, unit);
        lh_usize_t take = unit - inside;
        if (take > size)
        {
            take = size;
        }
        if (!inside && take == unit)
        {
            if (!cnor_fs_block_read(block, first, 1, data, take))
            {
                return lh_bool_false;
            }
        }
        else
        {
            if (!cnor_fs_block_read(block, first, 1, scratch, scratch_size))
            {
                return lh_bool_false;
            }
            lh_memory_std_copy(data, scratch + inside, take);
        }
        offset += take;
        data += take;
        size -= take;
    }
    return lh_bool_true;
}

lh_bool_t
cnor_fs_block_bytes_write(const cnor_fs_block_t *block, lh_u64_t offset, const lh_u8_t *data,
                          lh_usize_t size, lh_u8_t *scratch, lh_usize_t scratch_size)
{
    if (!valid(block, offset, data, size, scratch, scratch_size) || !block->write)
    {
        return lh_bool_false;
    }
    lh_usize_t unit = block->geometry.bytes;
    lh_u32_t shift;
    if (!cnor_fs_block_shift(block->geometry.bytes, &shift))
    {
        return lh_bool_false;
    }
    while (size)
    {
        lh_u64_t first = offset >> shift;
        lh_usize_t inside = (lh_usize_t)lh_addr_align_by_offset(offset, unit);
        lh_usize_t take = unit - inside;
        if (take > size)
        {
            take = size;
        }
        if (!inside && take == unit)
        {
            if (!cnor_fs_block_write(block, first, 1, data, take))
            {
                return lh_bool_false;
            }
        }
        else
        {
            if (!cnor_fs_block_read(block, first, 1, scratch, scratch_size))
            {
                return lh_bool_false;
            }
            lh_memory_std_copy(scratch + inside, data, take);
            if (!cnor_fs_block_write(block, first, 1, scratch, scratch_size))
            {
                return lh_bool_false;
            }
        }
        offset += take;
        data += take;
        size -= take;
    }
    return lh_bool_true;
}

lh_bool_t
cnor_fs_block_bytes_zero(const cnor_fs_block_t *block, lh_u64_t offset, lh_u64_t size,
                         lh_u8_t *scratch, lh_usize_t scratch_size)
{
    lh_u64_t capacity;
    lh_u32_t shift;
    if (!cnor_fs_block_capacity(block, &capacity) || !block->write || offset > capacity ||
        size > capacity - offset || !scratch || scratch_size < block->geometry.bytes ||
        !cnor_fs_block_shift(block->geometry.bytes, &shift))
    {
        return lh_bool_false;
    }
    lh_usize_t unit = block->geometry.bytes;
    while (size)
    {
        lh_u64_t first = offset >> shift;
        lh_usize_t inside = (lh_usize_t)lh_addr_align_by_offset(offset, unit);
        lh_usize_t take = unit - inside;
        if (take > size)
        {
            take = (lh_usize_t)size;
        }
        if (take != unit && !cnor_fs_block_read(block, first, 1, scratch, scratch_size))
        {
            return lh_bool_false;
        }
        lh_memory_std_set(scratch + inside, 0u, take);
        if (!cnor_fs_block_write(block, first, 1, scratch, scratch_size))
        {
            return lh_bool_false;
        }
        offset += take;
        size -= take;
    }
    return lh_bool_true;
}
