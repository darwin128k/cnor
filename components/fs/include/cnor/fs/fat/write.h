/**
 * @file
 * @brief Opt-in fixed-length FAT16 and FAT32 overwrite adapter.
 */
#ifndef CNOR_FS_FAT_WRITE_H
#define CNOR_FS_FAT_WRITE_H

#include "cnor/fs/fat.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Initialize an existing, exclusively owned FAT volume for bounded overwrite.
 * The caller must provision a trusted, clean and independently consistency-checked volume.
 * In particular, files and directories must not share allocated clusters.
 * The adapter does not perform a full filesystem check or repair cross-linked allocations.
 * Existing files may be overwritten, but not extended, truncated, created, removed or renamed.
 * These changes can be added through cnor/fs/fat/resize.h, cnor/fs/fat/rename.h,
 * cnor/fs/fat/create.h, cnor/fs/fat/mkdir.h and cnor/fs/fat/remove.h,
 * and the time of changes through cnor/fs/fat/stamp.h.
 * Directory records, allocation tables, timestamps and archive attributes remain unchanged.
 * The caller serializes access, and no other actor may mutate the backing media while mounted.
 * The block provider must support writes and flush, and both volume ends must be block-aligned.
 * A successful nonempty native write includes a successful provider flush.
 * I/O failure may leave partial changes; this is not a journal or an atomic transaction.
 * @param[out] volume Fresh stable storage, not currently mounted.
 * @param[in] kind Required FAT16 or FAT32 variant.
 * @param[in] block Initialized provider kept live until unmount.
 * @param[in] base Byte offset of the partition on the provider.
 * @param[in] length Accessible volume bytes, including any unused trailing space.
 * @param[out] slots Stable caller-owned open-file slots.
 * @param[in] count Number of slots, nonzero and within native cookie range.
 * @param[out] scratch At least one logical block, disjoint from all other buffers and media.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true when the writable provider is initialized and safe geometry is established.
 */
lh_bool_t
cnor_fs_fat_write_init(cnor_fs_fat_t *volume, cnor_fs_fat_kind_t kind, const cnor_fs_block_t *block,
                       lh_u64_t base, lh_u64_t length, cnor_fs_fat_slot_t *slots, lh_usize_t count,
                       lh_u8_t *scratch, lh_usize_t scratch_size);

#endif /* CNOR_FS_FAT_WRITE_H */
