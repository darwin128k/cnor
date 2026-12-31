/**
 * @file
 * @brief VFAT long-name record assembly, shared by FAT16 and FAT32.
 */
#ifndef CNOR_FS_FAT_LFN_H
#define CNOR_FS_FAT_LFN_H

#include "cnor/fs/fat/name.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief Pending long-name sequence carried across directory sectors and clusters.
 * The units are kept in logical name order: the first units hold the beginning
 * of the name and the last record holds its end, terminator and padding.
 */
struct cnor_fs_fat_lfn
{
    /**
     * @brief UTF-16 units including final record padding.
     */
    lh_uint16_t units[CNOR_FS_FAT_LFN_RECORDS * CNOR_FS_FAT_LFN_UNITS];
    /**
     * @brief Number of UTF-16 units supplied by the sequence.
     */
    lh_size_t capacity;
    /**
     * @brief Next expected descending ordinal, zero after a complete sequence.
     */
    lh_uint8_t remaining;
    /**
     * @brief Required short alias checksum.
     */
    lh_uint8_t checksum;
    /**
     * @brief Whether the sequence has a valid last-record start.
     */
    lh_bool_t valid;
};
/**
 * @brief Alias for one pending long-name sequence.
 */
typedef struct cnor_fs_fat_lfn cnor_fs_fat_lfn_t;

/**
 * @brief Reset pending records without touching their unused unit storage.
 * @param[out] state Fresh or previously used sequence state.
 */
void
cnor_fs_fat_lfn_reset(cnor_fs_fat_lfn_t *state);

/**
 * @brief Consume one long-name record, discarding malformed sequences.
 * @param[in,out] state Pending directory long-name state.
 * @param[in] entry Complete directory record with long-name attribute.
 */
void
cnor_fs_fat_lfn_add(cnor_fs_fat_lfn_t *state, const lh_uint8_t *entry);

/**
 * @brief Compute the alias checksum of one short directory record.
 * @param[in] entry Readable complete short directory record.
 * @return Eight-bit checksum over the eleven alias bytes.
 */
lh_uint8_t
cnor_fs_fat_lfn_checksum(const lh_uint8_t *entry);

/**
 * @brief Measure the validated long name of one complete sequence.
 * @param[in] state Complete long-name sequence.
 * @param[in] entry Following live short directory record.
 * @param[out] length Writable name length in UTF-16 units, unchanged on failure.
 * @return true for a complete sequence with an agreeing checksum and valid padding.
 *
 * The name must reach into the last record of the sequence and end with a NUL
 * unit followed by padding. A sequence without a terminator fills its whole
 * capacity and is accepted only when that capacity stays within the maximum
 * name length.
 */
lh_bool_t
cnor_fs_fat_lfn_length(const cnor_fs_fat_lfn_t *state, const lh_uint8_t *entry, lh_size_t *length);

/**
 * @brief Copy the validated long name of one complete sequence.
 * @param[in] state Complete long-name sequence.
 * @param[in] entry Following live short directory record.
 * @param[out] units Writable destination for the name units.
 * @param[in] capacity Available units in units.
 * @param[out] count Writable number of name units, unchanged on failure.
 * @return true for a complete sequence with an agreeing checksum and valid padding.
 */
lh_bool_t
cnor_fs_fat_lfn_extract(const cnor_fs_fat_lfn_t *state, const lh_uint8_t *entry, lh_uint16_t *units,
                        lh_size_t capacity, lh_size_t *count);

/**
 * @brief Match a complete long name against a requested component.
 * @param[in] state Complete long-name sequence.
 * @param[in] entry Following live short directory record.
 * @param[in] name Validated requested component with folded units.
 * @return true only on an exact folded name of the same length.
 */
lh_bool_t
cnor_fs_fat_lfn_matches(const cnor_fs_fat_lfn_t *state, const lh_uint8_t *entry,
                        const cnor_fs_fat_name_t *name);

#endif /* CNOR_FS_FAT_LFN_H */
