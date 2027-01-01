/**
 * @file
 * @brief Canonical component names for both FAT short aliases and VFAT long names.
 */
#ifndef CNOR_FS_FAT_NAME_H
#define CNOR_FS_FAT_NAME_H

#include "cnor/fs/fat/format.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief One validated path component in UTF-16 units and optional ASCII 8.3 form.
 */
struct cnor_fs_fat_name
{
    /**
     * @brief Folded UTF-16 units of the requested name.
     */
    lh_u16_t units[CNOR_FS_FAT_LFN_MAX];
    /**
     * @brief Number of meaningful UTF-16 units.
     */
    lh_usize_t count;
    /**
     * @brief Whether an ASCII 8.3 alias can represent the name.
     */
    lh_bool_t short_valid;
    /**
     * @brief Space-padded ASCII short alias when representable.
     */
    lh_u8_t short_name[CNOR_FS_FAT_NAME_BYTES];
};
/**
 * @brief Alias for one bounded component.
 */
typedef struct cnor_fs_fat_name cnor_fs_fat_name_t;

/**
 * @brief Fold ASCII case while preserving all other UTF-16 units exactly.
 * @param[in] unit One code unit.
 * @return Folded unit.
 */
lh_u16_t
cnor_fs_fat_fold(lh_u16_t unit);

/**
 * @brief Decode a valid UTF-8 component without allocation or locale dependencies.
 * @param[in,out] path Cursor at a component, advanced past its separator on success.
 * @param[out] name Validated name, including an alias when possible.
 * @return true for a supported canonical name at most 255 UTF-16 units long.
 */
lh_bool_t
cnor_fs_fat_name_parse(const char **path, cnor_fs_fat_name_t *name);

/**
 * @brief Check the portable ASCII subset of short aliases.
 * @param[in] value A folded code unit.
 * @return true for a legal ASCII short-name character.
 */
lh_bool_t
cnor_fs_fat_short_character(lh_u16_t value);

/**
 * @brief Match an ordinary live short directory entry.
 * @param[in] entry Readable complete directory entry.
 * @param[in] name Validated requested name.
 * @return true for an exact match of the normalized 8.3 alias.
 */
lh_bool_t
cnor_fs_fat_short_matches(const lh_u8_t *entry, const cnor_fs_fat_name_t *name);

#endif /* CNOR_FS_FAT_NAME_H */
