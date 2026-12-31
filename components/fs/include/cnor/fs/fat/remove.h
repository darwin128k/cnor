/**
 * @file
 * @brief Opt-in removal of files and empty directories on a writable FAT volume.
 */
#ifndef CNOR_FS_FAT_REMOVE_H
#define CNOR_FS_FAT_REMOVE_H

#include "cnor/fs/fat.h"
#include "lh/core/bool.h"

/**
 * @brief Let a writable volume remove its files and empty directories.
 * Open files, read-only entries and directories with entries stay. The record goes
 * first and the clusters are released afterwards, so an interruption can only leave
 * clusters without an owner. The data itself is not erased from the medium.
 * @param[in,out] volume Volume initialized by cnor_fs_fat_write_init, not mounted yet.
 * @return true for a writable volume.
 */
lh_bool_t
cnor_fs_fat_remove_enable(cnor_fs_fat_t *volume);

#endif /* CNOR_FS_FAT_REMOVE_H */
