/**
 * @file
 * @brief Opt-in length change of existing files on a writable FAT volume.
 */
#ifndef CNOR_FS_FAT_RESIZE_H
#define CNOR_FS_FAT_RESIZE_H

#include "cnor/fs/fat.h"
#include "lh/core/bool.h"

/**
 * @brief Let a writable volume extend and truncate its files.
 * Added bytes are zero-filled before the directory record covers them. A file that is
 * open through another cookie keeps its length. A clock added through
 * cnor/fs/fat/stamp.h dates the change.
 *
 * The order of the updates never exposes foreign data. An interruption can leave
 * clusters without an owner, a chain that is longer than its file, or unequal table
 * copies. The provider refuses such a file; a filesystem checker repairs it.
 * @param[in,out] volume Volume initialized by cnor_fs_fat_write_init, not mounted yet.
 * @return true for a writable volume.
 */
lh_bool_t
cnor_fs_fat_resize_enable(cnor_fs_fat_t *volume);

#endif /* CNOR_FS_FAT_RESIZE_H */
