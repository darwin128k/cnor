/**
 * @file
 * @brief Opt-in renaming and moving of files and directories on a writable FAT volume.
 */
#ifndef CNOR_FS_FAT_RENAME_H
#define CNOR_FS_FAT_RENAME_H

#include "cnor/fs/fat.h"
#include "lh/core/bool.h"

/**
 * @brief Let a writable volume rename its files and directories.
 * A new name follows the rules of cnor/fs/fat/create.h and never replaces an entry.
 * Open files and read-only entries keep their names.
 *
 * Within one directory a single write changes to a name without long-name records.
 * Every other change stores the new record before the old one is erased: an interruption
 * between the two leaves both names, which a filesystem checker has to resolve before
 * further changes.
 * @param[in,out] volume Volume initialized by cnor_fs_fat_write_init, not mounted yet.
 * @return true for a writable volume.
 */
lh_bool_t
cnor_fs_fat_rename_enable(cnor_fs_fat_t *volume);

#endif /* CNOR_FS_FAT_RENAME_H */
