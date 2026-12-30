/**
 * @file
 * @brief Lookup and enumeration in fixed or cluster-based FAT directories.
 */
#ifndef CNOR_FAT_DIRECTORY_H
#define CNOR_FAT_DIRECTORY_H

#include "adapters/storage/fat/fat.h"
#include "adapters/storage/fat/name.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Search a fixed root or a finite directory chain for a unique filename.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] name Validated component.
 * @param[out] result Complete matching directory entry.
 * @return true for one unique entry and readable directory data.
 */
cnor_bool_t
cnor_fat_lookup(const cnor_fat_t *volume, cnor_uint32_t directory, const cnor_fat_name_t *name,
                cnor_uint8_t *result);

/**
 * @brief One listed directory entry with its on-disk record and long name.
 */
struct cnor_fat_listing
{
    /**
     * @brief Complete short directory record of the entry.
     */
    cnor_uint8_t entry[CNOR_FAT_ENTRY_BYTES];
    /**
     * @brief Meaningful UTF-16 units of the long name, when one is present.
     */
    cnor_uint16_t units[CNOR_FAT_LFN_MAX];
    /**
     * @brief Number of meaningful UTF-16 units.
     */
    cnor_size_t count;
    /**
     * @brief Whether the entry carries a valid long name.
     */
    cnor_bool_t long_name;
};
/**
 * @brief Alias for one listed directory entry.
 */
typedef struct cnor_fat_listing cnor_fat_listing_t;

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
cnor_bool_t
cnor_fat_list(const cnor_fat_t *volume, cnor_uint32_t directory, cnor_size_t index,
              cnor_fat_listing_t *listing);

#endif /* CNOR_FAT_DIRECTORY_H */
