/**
 * @file
 * @brief Bounded byte access over the native block contract.
 */
#include "cnor/fs/ext2/reader.h"
#include "cnor/fs/block/bytes.h"
#include "lh/math/range.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_fs_ext2_read(const cnor_fs_ext2_reader_t *reader, lh_uint64_t offset, lh_uint8_t *data,
                  lh_size_t size)
{
    if (!reader || !reader->block || (!data && size))
    {
        return LH_FALSE;
    }
    return lh_math_range_u64(reader->length, offset, size) &&
           cnor_fs_block_bytes_read(reader->block, reader->base + offset, data, size,
                                    reader->scratch, reader->scratch_size);
}
