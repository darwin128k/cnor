/**
 * @file
 * @brief Bounds-checked block provider operations.
 */
#include "cnor/block.h"
#include "cnor/math.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_block_shift(cnor_uint32_t bytes, cnor_uint32_t *shift)
{
    return cnor_math_pow2_shift_u32(bytes, shift);
}

cnor_bool_t
cnor_block_capacity(const cnor_block_t *block, cnor_uint64_t *bytes)
{
    cnor_uint32_t shift;
    if (!block || !bytes || !block->read || !block->geometry.count ||
        !cnor_block_shift(block->geometry.bytes, &shift) ||
        block->geometry.count > (CNOR_UINT64_MAX >> shift))
    {
        return CNOR_FALSE;
    }
    *bytes = block->geometry.count << shift;
    return CNOR_TRUE;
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
static cnor_bool_t
valid(const cnor_block_t *block, cnor_uint64_t first, cnor_size_t count, const void *data,
      cnor_size_t size)
{
    cnor_uint64_t capacity;
    return cnor_block_capacity(block, &capacity) && data && count &&
           first < block->geometry.count && count <= block->geometry.count - first &&
           count <= size / block->geometry.bytes;
}

cnor_bool_t
cnor_block_read(const cnor_block_t *block, cnor_uint64_t first, cnor_size_t count,
                cnor_uint8_t *data, cnor_size_t size)
{
    return valid(block, first, count, data, size) &&
           block->read(block->context, first, count, data);
}

cnor_bool_t
cnor_block_write(const cnor_block_t *block, cnor_uint64_t first, cnor_size_t count,
                 const cnor_uint8_t *data, cnor_size_t size)
{
    return valid(block, first, count, data, size) && block->write &&
           block->write(block->context, first, count, data);
}

cnor_bool_t
cnor_block_flush(const cnor_block_t *block)
{
    cnor_uint64_t bytes;
    return cnor_block_capacity(block, &bytes) && block->flush && block->flush(block->context);
}
