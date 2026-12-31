/**
 * @file
 * @brief Opt-in creation of directories on a writable FAT volume.
 */
#ifndef CNOR_FS_FAT_MKDIR_H
#define CNOR_FS_FAT_MKDIR_H

#include "cnor/fs/fat.h"
#include "lh/core/bool.h"

/**
 * @brief Let a writable volume create directories in its existing directories.
 * A name follows the rules of cnor/fs/fat/create.h. The new directory is complete
 * and flushed before its record refers to it.
 * @param[in,out] volume Volume initialized by cnor_fs_fat_write_init, not mounted yet.
 * @return true for a writable volume.
 */
lh_bool_t
cnor_fs_fat_mkdir_enable(cnor_fs_fat_t *volume);

#endif /* CNOR_FS_FAT_MKDIR_H */
