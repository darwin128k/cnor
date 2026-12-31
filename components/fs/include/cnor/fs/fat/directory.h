/**
 * @file
 * @brief Lookup and enumeration in fixed or cluster-based FAT directories.
 */
#ifndef CNOR_FS_FAT_DIRECTORY_H
#define CNOR_FS_FAT_DIRECTORY_H

#include "cnor/fs/fat.h"
#include "cnor/fs/fat/name.h"
#include "lh/numeric/fixed/types.h"
#include "lh/bool.h"

/**
 * @brief Search a fixed root or a finite directory chain for a unique filename.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] name Validated component.
 * @param[out] result Complete matching directory entry.
 * @return true for one unique entry and readable directory data.
 */
lh_bool_t
cnor_fs_fat_lookup(const cnor_fs_fat_t *volume, lh_uint32_t directory,
                   const cnor_fs_fat_name_t *name, lh_uint8_t *result);

/**
 * @brief One listed directory entry with its on-disk record and long name.
 */
struct cnor_fs_fat_listing
{
    /**
     * @brief Complete short directory record of the entry.
     */
    lh_uint8_t entry[CNOR_FS_FAT_ENTRY_BYTES];
    /**
     * @brief Meaningful UTF-16 units of the long name, when one is present.
     */
    lh_uint16_t units[CNOR_FS_FAT_LFN_MAX];
    /**
     * @brief Number of meaningful UTF-16 units.
     */
    lh_size_t count;
    /**
     * @brief Whether the entry carries a valid long name.
     */
    lh_bool_t long_name;
};
/**
 * @brief Alias for one listed directory entry.
 */
typedef struct cnor_fs_fat_listing cnor_fs_fat_listing_t;

/**
 * @brief Read one live entry of a directory by its position.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] index Zero-based position among the live entries.
 * @param[out] listing Writable listing, unchanged on failure.
 * @return true when the entry exists and was reported.
 *
 * Deleted records, volume labels, reserved records and long-name records are
 * not listed. A position beyond the last live entry is not an error.
 */
lh_bool_t
cnor_fs_fat_list(const cnor_fs_fat_t *volume, lh_uint32_t directory, lh_size_t index,
                 cnor_fs_fat_listing_t *listing);

#endif /* CNOR_FS_FAT_DIRECTORY_H */
