/**
 * @file
 * @brief Minimal fixed-extent filesystem over any logical block provider.
 */
#ifndef CNOR_FS_EXTENT_H
#define CNOR_FS_EXTENT_H

#include "cnor/fs/extent/entry.h"
#include "cnor/fs/block.h"
#include "cnor/fs.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Volatile pre-provisioned extent volume, not an on-disk filesystem format.
 * File data resides on the supplied block device; metadata is caller-owned RAM.
 */
struct cnor_fs_extent
{
    /**
     * @brief Borrowed logical block device.
     */
    const cnor_fs_block_t *block;
    /**
     * @brief Borrowed stable directory entries.
     */
    cnor_fs_extent_entry_t *entries;
    /**
     * @brief Number of directory entries.
     */
    lh_usize_t count;
    /**
     * @brief Disjoint sector scratch, exclusively used for byte transfers.
     */
    lh_u8_t *scratch;
    /**
     * @brief Accessible scratch bytes.
     */
    lh_usize_t scratch_size;
    /**
     * @brief Native filesystem provider to mount.
     */
    cnor_fs_t fs;
};
/**
 * @brief Alias for one fixed-extent volume.
 */
typedef struct cnor_fs_extent cnor_fs_extent_t;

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
lh_bool_t
cnor_fs_extent_init(cnor_fs_extent_t *volume, const cnor_fs_block_t *block,
                    cnor_fs_extent_entry_t *entries, lh_usize_t count, lh_u8_t *scratch,
                    lh_usize_t scratch_size);

#endif /* CNOR_FS_EXTENT_H */
