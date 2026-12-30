/**
 * @file
 * @brief Bounded byte access over the native block contract.
 */
#include "adapters/storage/ext2/reader.h"
#include "cnor/block/bytes.h"
#include "cnor/math.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_ext2_read(const cnor_ext2_reader_t *reader, cnor_uint64_t offset, cnor_uint8_t *data,
               cnor_size_t size)
{
    if (!reader || !reader->block || (!data && size))
    {
        return CNOR_FALSE;
    }
    return cnor_math_range_u64(reader->length, offset, size) &&
           cnor_block_bytes_read(reader->block, reader->base + offset, data, size, reader->scratch,
                                 reader->scratch_size);
}
