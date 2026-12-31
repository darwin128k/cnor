/**
 * @file
 * @brief Bounded byte access over the native block contract.
 */
#include "cnor/fs/ext2/reader.h"
#include "cnor/fs/block/bytes.h"
#include "lh/core/util/interval.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_fs_ext2_read(const cnor_fs_ext2_reader_t *reader, lh_u64_t offset, lh_u8_t *data,
                  lh_usize_t size)
{
    if (!reader || !reader->block || (!data && size))
    {
        return lh_bool_false;
    }
    return lh_interval_ropen_contains_range_by_size(0u, reader->length, offset, size) &&
           cnor_fs_block_bytes_read(reader->block, reader->base + offset, data, size,
                                    reader->scratch, reader->scratch_size);
}
