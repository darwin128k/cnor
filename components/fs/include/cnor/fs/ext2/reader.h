/**
 * @file
 * @brief Bounded byte access to an ext2 volume.
 */
#ifndef CNOR_FS_EXT2_READER_H
#define CNOR_FS_EXT2_READER_H

#include "cnor/fs/block.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief Read-only view of one ext2 volume over a block provider.
 */
struct cnor_fs_ext2_reader
{
    /**
     * @brief Borrowed readable block provider.
     */
    const cnor_fs_block_t *block;
    /**
     * @brief Byte offset of the volume on the block provider.
     */
    lh_uint64_t base;
    /**
     * @brief Accessible volume length in bytes.
     */
    lh_uint64_t length;
    /**
     * @brief Disjoint logical-block transfer scratch.
     */
    lh_uint8_t *scratch;
    /**
     * @brief Accessible scratch size in bytes.
     */
    lh_size_t scratch_size;
};
/**
 * @brief Alias for one bounded volume view.
 */
typedef struct cnor_fs_ext2_reader cnor_fs_ext2_reader_t;

/**
 * @brief Read bytes strictly within the supplied volume extent.
 * @param[in] reader Live volume view.
 * @param[in] offset Relative byte offset.
 * @param[out] data Disjoint writable output.
 * @param[in] size Requested bytes.
 * @return true on complete in-range transfer.
 */
lh_bool_t
cnor_fs_ext2_read(const cnor_fs_ext2_reader_t *reader, lh_uint64_t offset, lh_uint8_t *data,
                  lh_size_t size);

#endif /* CNOR_FS_EXT2_READER_H */
