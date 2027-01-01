/**
 * @file
 * @brief Lookup and enumeration in fixed or cluster-based FAT directories.
 */
#ifndef CNOR_FS_FAT_DIRECTORY_H
#define CNOR_FS_FAT_DIRECTORY_H

#include "cnor/fs/fat.h"
#include "cnor/fs/fat/name.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Search a fixed root or a finite directory chain for a unique filename.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] name Validated component.
 * @param[out] result Complete matching directory entry.
 * @param[out] address Volume offset of the entry, or NULL if it is not needed.
 * @return true for one unique entry and readable directory data.
 */
lh_bool_t
cnor_fs_fat_lookup(const cnor_fs_fat_t *volume, lh_u32_t directory, const cnor_fs_fat_name_t *name,
                   lh_u8_t *result, lh_u64_t *address);

/**
 * @brief Read the first cluster of a directory record.
 * @param[in] volume Live volume.
 * @param[in] record Complete directory record.
 * @param[out] cluster First cluster, zero for an empty file.
 * @return true for a cluster number that the FAT variant can express.
 */
lh_bool_t
cnor_fs_fat_first_cluster(const cnor_fs_fat_t *volume, const lh_u8_t *record, lh_u32_t *cluster);

/**
 * @brief Step from a directory into one of its directories.
 * @param[in] volume Live volume.
 * @param[in] name Validated name of the inner directory.
 * @param[in,out] directory First cluster, or zero for the fixed FAT16 root;
 * unspecified on failure.
 * @return true if the name belongs to a directory with a valid first cluster.
 */
lh_bool_t
cnor_fs_fat_enter(const cnor_fs_fat_t *volume, const cnor_fs_fat_name_t *name, lh_u32_t *directory);

/**
 * @brief Walk to the directory that holds the last component of a path.
 * @param[in] volume Live volume.
 * @param[in] path Canonical relative path with at least one component.
 * @param[out] directory First cluster, or zero for the fixed FAT16 root.
 * @param[out] name Parsed last component.
 * @param[out] last Start of the last component within the path, or NULL if it is not needed.
 * @return true when every parent component is an existing directory.
 */
lh_bool_t
cnor_fs_fat_parent(const cnor_fs_fat_t *volume, const char *path, lh_u32_t *directory,
                   cnor_fs_fat_name_t *name, const char **last);

/**
 * @brief Free consecutive records for a new name, counted from the start of the directory.
 */
struct cnor_fs_fat_vacancy
{
    /**
     * @brief First record of the run.
     */
    lh_u32_t first;
    /**
     * @brief Length of the run in records.
     */
    lh_u32_t records;
    /**
     * @brief Record that ends the directory now, or the first one after the run.
     * Records of the run behind it have unknown contents.
     */
    lh_u32_t end;
    /**
     * @brief Number of records by which the directory is too short.
     */
    lh_u32_t missing;
    /**
     * @brief Whether the record after the run has to end the directory from now on.
     */
    lh_bool_t follower;
};
/**
 * @brief Alias for the place of a new name.
 */
typedef struct cnor_fs_fat_vacancy cnor_fs_fat_vacancy_t;

/**
 * @brief Prove that a name is unused and find free consecutive records.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] name Validated component.
 * @param[in] records Nonzero number of records that the new name needs.
 * @param[out] vacancy Free run, possibly reaching beyond the directory.
 * @return true if the whole directory was read and does not contain the name.
 */
lh_bool_t
cnor_fs_fat_directory_vacancy(const cnor_fs_fat_t *volume, lh_u32_t directory,
                              const cnor_fs_fat_name_t *name, lh_u32_t records,
                              cnor_fs_fat_vacancy_t *vacancy);

/**
 * @brief Convert the position of a directory record to its volume offset.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] position Number of records in front of it.
 * @param[out] address Volume offset.
 * @return true for a position inside the directory.
 */
lh_bool_t
cnor_fs_fat_directory_address(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_u32_t position,
                              lh_u64_t *address);

/**
 * @brief One listed directory entry with its on-disk record and long name.
 */
struct cnor_fs_fat_listing
{
    /**
     * @brief Complete short directory record of the entry.
     */
    lh_u8_t entry[CNOR_FS_FAT_ENTRY_BYTES];
    /**
     * @brief Meaningful UTF-16 units of the long name, when one is present.
     */
    lh_u16_t units[CNOR_FS_FAT_LFN_MAX];
    /**
     * @brief Number of meaningful UTF-16 units.
     */
    lh_usize_t count;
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
cnor_fs_fat_list(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_usize_t index,
                 cnor_fs_fat_listing_t *listing);

/**
 * @brief Prove that a directory contains nothing but its links.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster of the directory, not the fixed root.
 * @return true if the whole directory was read and has no entry.
 */
lh_bool_t
cnor_fs_fat_directory_empty(const cnor_fs_fat_t *volume, lh_u32_t directory);

/**
 * @brief Mark only the long name in front of a record as deleted.
 * @param[in] volume Live writable volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] address Volume offset of a record in this directory.
 * @return true once nothing of a long name is left in front of the record.
 */
lh_bool_t
cnor_fs_fat_directory_strip(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_u64_t address);

/**
 * @brief Mark a record and the long name in front of it as deleted.
 * The record goes first: a long name without its record is ignored by every reader.
 * @param[in] volume Live writable volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] address Volume offset of a live record in this directory.
 * @return true once the record and its long name are marked.
 */
lh_bool_t
cnor_fs_fat_directory_erase(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_u64_t address);

#endif /* CNOR_FS_FAT_DIRECTORY_H */
