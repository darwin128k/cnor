/**
 * @file
 * @brief Construction of VFAT long-name records.
 */
#ifndef CNOR_FS_FAT_LFN_ENCODE_H
#define CNOR_FS_FAT_LFN_ENCODE_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Build one of the records that hold a long name, keeping the case of its letters.
 * The record with the end of the name has the highest ordinal and is stored first.
 * @param[in] component Start of a name that cnor_fs_fat_name_parse has accepted; it ends
 * at a slash or a terminator.
 * @param[in] ordinal Number of the record, starting with one for the first characters.
 * @param[in] checksum Checksum of the alias from cnor_fs_fat_lfn_checksum.
 * @param[out] record Complete directory record.
 * @return true if the name reaches into this record.
 */
lh_bool_t
cnor_fs_fat_lfn_encode(const char *component, lh_u8_t ordinal, lh_u8_t checksum, lh_u8_t *record);

#endif /* CNOR_FS_FAT_LFN_ENCODE_H */
