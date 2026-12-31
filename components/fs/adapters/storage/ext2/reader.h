/**
 * @file
 * @brief Bounded byte access to an ext2 volume.
 */
#ifndef CNOR_EXT2_READER_H
#define CNOR_EXT2_READER_H

#include "cnor/block.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Read-only view of one ext2 volume over a block provider.
 */
struct cnor_ext2_reader
{
    /**
     * @brief Borrowed readable block provider.
     */
    const cnor_block_t *block;
    /**
     * @brief Byte offset of the volume on the block provider.
     */
    cnor_uint64_t base;
    /**
     * @brief Accessible volume length in bytes.
     */
    cnor_uint64_t length;
    /**
     * @brief Disjoint logical-block transfer scratch.
     */
    cnor_uint8_t *scratch;
    /**
     * @brief Accessible scratch size in bytes.
     */
    cnor_size_t scratch_size;
};
/**
 * @brief Alias for one bounded volume view.
 */
typedef struct cnor_ext2_reader cnor_ext2_reader_t;

/**
 * @brief Read bytes strictly within the supplied volume extent.
 * @param[in] reader Live volume view.
 * @param[in] offset Relative byte offset.
 * @param[out] data Disjoint writable output.
 * @param[in] size Requested bytes.
 * @return true on complete in-range transfer.
 */
cnor_bool_t
cnor_ext2_read(const cnor_ext2_reader_t *reader, cnor_uint64_t offset, cnor_uint8_t *data,
               cnor_size_t size);

#endif /* CNOR_EXT2_READER_H */
