/**
 * @file
 * @brief Minimal fixed-extent filesystem over any logical block provider.
 */
#ifndef CNOR_EXTENT_H
#define CNOR_EXTENT_H

#include "adapters/storage/extent/entry.h"
#include "cnor/block.h"
#include "cnor/fs.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Volatile pre-provisioned extent volume, not an on-disk filesystem format.
 * File data resides on the supplied block device; metadata is caller-owned RAM.
 */
struct cnor_extent
{
    /**
     * @brief Borrowed logical block device.
     */
    const cnor_block_t *block;
    /**
     * @brief Borrowed stable directory entries.
     */
    cnor_extent_entry_t *entries;
    /**
     * @brief Number of directory entries.
     */
    cnor_size_t count;
    /**
     * @brief Disjoint sector scratch, exclusively used for byte transfers.
     */
    cnor_uint8_t *scratch;
    /**
     * @brief Accessible scratch bytes.
     */
    cnor_size_t scratch_size;
    /**
     * @brief Native filesystem provider to mount.
     */
    cnor_fs_t fs;
};
/**
 * @brief Alias for one fixed-extent volume.
 */
typedef struct cnor_extent cnor_extent_t;

/**
 * @brief Initialize a volume after checking all paths and extents.
 * No disk formatting, metadata writes or allocation occur.
 * @param[out] volume Fresh stable volume storage.
 * @param[in] block Initialized block device kept live until unmount.
 * @param[in,out] entries Stable metadata, null only for zero count.
 * @param[in] count Number of files, bounded by native cookie range.
 * @param[out] scratch At least one block, disjoint from file buffers and media.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true for unique paths and in-range nonoverlapping extents.
 */
cnor_bool_t
cnor_extent_init(cnor_extent_t *volume, const cnor_block_t *block, cnor_extent_entry_t *entries,
                 cnor_size_t count, cnor_uint8_t *scratch, cnor_size_t scratch_size);

#endif /* CNOR_EXTENT_H */
