/**
 * @file
 * @brief Generated 8.3 names for entries with a long name.
 */
#ifndef CNOR_FS_FAT_ALIAS_H
#define CNOR_FS_FAT_ALIAS_H

#include "cnor/fs/fat/name.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Largest number that distinguishes aliases; it leaves two characters of the name.
 */
#ifndef CNOR_FS_FAT_ALIAS_MAX
#    define CNOR_FS_FAT_ALIAS_MAX 99999u
#endif /* CNOR_FS_FAT_ALIAS_MAX */

/**
 * @brief Reduce a name to eight and three characters that every system accepts.
 * Spaces and all dots but the last are dropped, other unsupported units become an
 * underscore.
 * @param[in] name Validated name.
 * @param[out] basis Eleven bytes, padded with spaces; they still lack a number.
 */
void
cnor_fs_fat_alias_derive(const cnor_fs_fat_name_t *name, lh_u8_t *basis);

/**
 * @brief Add a tilde and a number to a reduced name, shortening it if needed.
 * @param[in] basis Eleven bytes of a reduced name.
 * @param[in] number Number from one to CNOR_FS_FAT_ALIAS_MAX.
 * @param[out] alias Eleven bytes, disjoint from the basis.
 */
void
cnor_fs_fat_alias_number(const lh_u8_t *basis, lh_u32_t number, lh_u8_t *alias);

/**
 * @brief Recognize an alias of a reduced name.
 * @param[in] basis Eleven bytes of the reduced name.
 * @param[in] alias Eleven bytes of any short name.
 * @return Number of the alias, or zero if it is none of this name.
 */
lh_u32_t
cnor_fs_fat_alias_recognize(const lh_u8_t *basis, const lh_u8_t *alias);

#endif /* CNOR_FS_FAT_ALIAS_H */
