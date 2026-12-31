/**
 * @file
 * @brief Opt-in creation of empty files on a writable FAT volume.
 */
#ifndef CNOR_FS_FAT_CREATE_H
#define CNOR_FS_FAT_CREATE_H

#include "cnor/fs/fat.h"
#include "lh/core/bool.h"

/**
 * @brief Let a writable volume create files in its existing directories.
 * A new name must fit the 8.3 form. Its base and its extension may each be in upper
 * or in lower case, but not mixed, because no long-name records are written.
 * A cluster-based directory grows when it is full; the fixed FAT16 root cannot.
 * Without a clock every new file carries the first date of the format.
 * @param[in,out] volume Volume initialized by cnor_fs_fat_write_init, not mounted yet.
 * @return true for a writable volume.
 */
lh_bool_t
cnor_fs_fat_create_enable(cnor_fs_fat_t *volume);

#endif /* CNOR_FS_FAT_CREATE_H */
