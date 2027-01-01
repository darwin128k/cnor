/**
 * @file
 * @brief Opt-in dates in the directory records of a writable FAT volume.
 */
#ifndef CNOR_FS_FAT_STAMP_H
#define CNOR_FS_FAT_STAMP_H

#include "cnor/fs/clock.h"
#include "cnor/fs/fat.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Let a writable volume store the time of its changes.
 * A new file or directory gets its creation time. A new length of a file is stored
 * together with its time; after other writes the time is stored when the file is closed.
 * A file whose time cannot be stored is closed nevertheless.
 * While the clock fails, or shows a year outside 1980 to 2107, existing dates remain.
 * @param[in,out] volume Volume initialized by cnor_fs_fat_write_init, not mounted yet.
 * @param[in] clock Borrowed clock, kept live until unmount.
 * @return true for a writable volume and a clock with its callback.
 */
lh_bool_t
cnor_fs_fat_stamp_enable(cnor_fs_fat_t *volume, const cnor_fs_clock_t *clock);

/**
 * @brief Put the current time into a record as its creation, its last write and last access.
 * Without a usable clock all three get the first date of the format.
 * @param[in] volume Live volume.
 * @param[in,out] record Complete directory record that is not stored yet.
 */
void
cnor_fs_fat_stamp_created(const cnor_fs_fat_t *volume, lh_u8_t *record);

/**
 * @brief Put the current time into a record as its last write and its last access.
 * Without a usable clock the record remains unchanged.
 * @param[in] volume Live volume.
 * @param[in,out] record Complete directory record.
 * @return true if the record carries the current time.
 */
lh_bool_t
cnor_fs_fat_stamp_written(const cnor_fs_fat_t *volume, lh_u8_t *record);

#endif /* CNOR_FS_FAT_STAMP_H */
