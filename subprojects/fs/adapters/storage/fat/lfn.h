/**
 * @file
 * @brief VFAT long-name record assembly, shared by FAT16 and FAT32.
 */
#ifndef CNOR_FAT_LFN_H
#define CNOR_FAT_LFN_H
#include "adapters/storage/fat/name.h"

/**
 * @brief Pending long-name sequence carried across directory sectors and clusters.
 */
struct cnor_fat_lfn
{
    /**
     * @brief UTF-16 units including final record padding.
     */
    uint16_t units[CNOR_FAT_LFN_RECORDS * CNOR_FAT_LFN_UNITS];
    /**
     * @brief Number of UTF-16 units supplied by the sequence.
     */
    size_t capacity;
    /**
     * @brief Next expected descending ordinal, zero after a complete sequence.
     */
    uint8_t remaining;
    /**
     * @brief Required short alias checksum.
     */
    uint8_t checksum;
    /**
     * @brief Whether the sequence has a valid last-record start.
     */
    bool valid;
};
/**
 * @brief Alias for one pending long-name sequence.
 */
typedef struct cnor_fat_lfn cnor_fat_lfn_t;

/**
 * @brief Reset pending records without touching their unused unit storage.
 * @param[out] state Fresh or previously used sequence state.
 */
void
cnor_fat_lfn_reset(cnor_fat_lfn_t *state);

/**
 * @brief Consume one long-name record, discarding malformed sequences.
 * @param[in,out] state Pending directory long-name state.
 * @param[in] entry Complete directory record with long-name attribute.
 */
void
cnor_fat_lfn_add(cnor_fat_lfn_t *state, const uint8_t *entry);

/**
 * @brief Match a complete valid long name attached to its short alias.
 * @param[in] state Pending long-name sequence.
 * @param[in] entry Following live short directory record.
 * @param[in] name Validated requested component.
 * @return true only on exact folded name, ordinal, checksum and padding agreement.
 */
bool
cnor_fat_lfn_matches(const cnor_fat_lfn_t *state, const uint8_t *entry,
                     const cnor_fat_name_t *name);
#endif
