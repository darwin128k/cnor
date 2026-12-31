/**
 * @file
 * @brief Bounds-checked block provider operations.
 */
#include "cnor/fs/block.h"
#include "lh/core/math/ops.h"
#include "lh/core/bit/scan.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_fs_block_shift(lh_u32_t bytes, lh_u32_t *shift)
{
    if (!shift || !lh_math_is_power_of_two(bytes))
    {
        return lh_bool_false;
    }
    *shift = (lh_u32_t)lh_bit_scan_forward_u32(bytes);
    return lh_bool_true;
}

lh_bool_t
cnor_fs_block_capacity(const cnor_fs_block_t *block, lh_u64_t *bytes)
{
    lh_u32_t shift;
    if (!block || !bytes || !block->read || !block->geometry.count ||
        !cnor_fs_block_shift(block->geometry.bytes, &shift) ||
        block->geometry.count > (LH_U64_T_MAX >> shift))
    {
        return lh_bool_false;
    }
    *bytes = block->geometry.count << shift;
    return lh_bool_true;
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
static lh_bool_t
valid(const cnor_fs_block_t *block, lh_u64_t first, lh_usize_t count, const void *data,
      lh_usize_t size)
{
    lh_u64_t capacity;
    return cnor_fs_block_capacity(block, &capacity) && data && count &&
           first < block->geometry.count && count <= block->geometry.count - first &&
           count <= size / block->geometry.bytes;
}

lh_bool_t
cnor_fs_block_read(const cnor_fs_block_t *block, lh_u64_t first, lh_usize_t count, lh_u8_t *data,
                   lh_usize_t size)
{
    return valid(block, first, count, data, size) &&
           block->read(block->context, first, count, data);
}

lh_bool_t
cnor_fs_block_write(const cnor_fs_block_t *block, lh_u64_t first, lh_usize_t count,
                    const lh_u8_t *data, lh_usize_t size)
{
    return valid(block, first, count, data, size) && block->write &&
           block->write(block->context, first, count, data);
}

lh_bool_t
cnor_fs_block_flush(const cnor_fs_block_t *block)
{
    lh_u64_t bytes;
    return cnor_fs_block_capacity(block, &bytes) && block->flush && block->flush(block->context);
}
