/**
 * @file
 * @brief Prepare and store the directory record of a new name.
 */
#ifndef CNOR_FS_FAT_ENTRY_H
#define CNOR_FS_FAT_ENTRY_H

#include "cnor/fs/fat.h"
#include "cnor/fs/fat/directory.h"
#include "cnor/fs/fat/format.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Record that is not stored yet, with its place in the directory.
 */
struct cnor_fs_fat_entry
{
    /**
     * @brief First cluster of the containing directory, zero for the fixed FAT16 root.
     */
    lh_u32_t directory;
    /**
     * @brief Free place in the directory; none if the directory has to grow first.
     */
    cnor_fs_fat_vacancy_t vacancy;
    /**
     * @brief Complete record; the caller adds attributes and the first cluster.
     */
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
};
/**
 * @brief Alias for a record that is not stored yet.
 */
typedef struct cnor_fs_fat_entry cnor_fs_fat_entry_t;

/**
 * @brief Check a new name and find a place for it without changing the volume.
 * The record describes an empty file with the first date of the format.
 * @param[in] volume Live writable volume.
 * @param[in] path Canonical relative path that does not exist yet.
 * @param[out] entry Prepared record.
 * @return true for an unused 8.3 name in an existing directory.
 */
lh_bool_t
cnor_fs_fat_entry_prepare(const cnor_fs_fat_t *volume, const char *path,
                          cnor_fs_fat_entry_t *entry);

/**
 * @brief Store the first cluster in a record.
 * @param[in,out] record Complete directory record.
 * @param[in] cluster First cluster, zero for none.
 */
void
cnor_fs_fat_entry_first(lh_u8_t *record, lh_u32_t cluster);

/**
 * @brief Make a prepared record visible, extending a full directory first.
 * @param[in] volume Live writable volume, whose directory is unchanged since the preparation.
 * @param[in,out] entry Prepared record; its place is known afterwards even if it had to be added.
 * @return true after a flushed update; everything written before is flushed first.
 * False also if a full directory cannot grow.
 */
lh_bool_t
cnor_fs_fat_entry_store(const cnor_fs_fat_t *volume, cnor_fs_fat_entry_t *entry);

#endif /* CNOR_FS_FAT_ENTRY_H */
