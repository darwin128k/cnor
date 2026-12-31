/**
 * @file
 * @brief Bounds-checked block provider operations.
 */
#include "cnor/fs/block.h"
#include "lh/math/pow2.h"
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_fs_block_shift(lh_uint32_t bytes, lh_uint32_t *shift)
{
    return lh_math_pow2_shift_u32(bytes, shift);
}

lh_bool_t
cnor_fs_block_capacity(const cnor_fs_block_t *block, lh_uint64_t *bytes)
{
    lh_uint32_t shift;
    if (!block || !bytes || !block->read || !block->geometry.count ||
        !cnor_fs_block_shift(block->geometry.bytes, &shift) ||
        block->geometry.count > (LH_UINT64_MAX >> shift))
    {
        return LH_FALSE;
    }
    *bytes = block->geometry.count << shift;
    return LH_TRUE;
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
valid(const cnor_fs_block_t *block, lh_uint64_t first, lh_size_t count, const void *data,
      lh_size_t size)
{
    lh_uint64_t capacity;
    return cnor_fs_block_capacity(block, &capacity) && data && count &&
           first < block->geometry.count && count <= block->geometry.count - first &&
           count <= size / block->geometry.bytes;
}

lh_bool_t
cnor_fs_block_read(const cnor_fs_block_t *block, lh_uint64_t first, lh_size_t count,
                   lh_uint8_t *data, lh_size_t size)
{
    return valid(block, first, count, data, size) &&
           block->read(block->context, first, count, data);
}

lh_bool_t
cnor_fs_block_write(const cnor_fs_block_t *block, lh_uint64_t first, lh_size_t count,
                    const lh_uint8_t *data, lh_size_t size)
{
    return valid(block, first, count, data, size) && block->write &&
           block->write(block->context, first, count, data);
}

lh_bool_t
cnor_fs_block_flush(const cnor_fs_block_t *block)
{
    lh_uint64_t bytes;
    return cnor_fs_block_capacity(block, &bytes) && block->flush && block->flush(block->context);
}
