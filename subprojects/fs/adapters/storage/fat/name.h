/**
 * @file
 * @brief Canonical component names for both FAT short aliases and VFAT long names.
 */
#ifndef CNOR_FAT_NAME_H
#define CNOR_FAT_NAME_H

#include "adapters/storage/fat/format.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief One validated path component in UTF-16 units and optional ASCII 8.3 form.
 */
struct cnor_fat_name
{
    /**
     * @brief Folded UTF-16 units of the requested name.
     */
    cnor_uint16_t units[CNOR_FAT_LFN_MAX];
    /**
     * @brief Number of meaningful UTF-16 units.
     */
    cnor_size_t count;
    /**
     * @brief Whether an ASCII 8.3 alias can represent the name.
     */
    cnor_bool_t short_valid;
    /**
     * @brief Space-padded ASCII short alias when representable.
     */
    cnor_uint8_t short_name[CNOR_FAT_NAME_BYTES];
};
/**
 * @brief Alias for one bounded component.
 */
typedef struct cnor_fat_name cnor_fat_name_t;

/**
 * @brief Fold ASCII case while preserving all other UTF-16 units exactly.
 * @param[in] unit One code unit.
 * @return Folded unit.
 */
cnor_uint16_t
cnor_fat_fold(cnor_uint16_t unit);

/**
 * @brief Decode a valid UTF-8 component without allocation or locale dependencies.
 * @param[in,out] path Cursor at a component, advanced past its separator on success.
 * @param[out] name Validated name, including an alias when possible.
 * @return true for a supported canonical name at most 255 UTF-16 units long.
 */
cnor_bool_t
cnor_fat_name_parse(const char **path, cnor_fat_name_t *name);

/**
 * @brief Match an ordinary live short directory entry.
 * @param[in] entry Readable complete directory entry.
 * @param[in] name Validated requested name.
 * @return true for an exact match of the normalized 8.3 alias.
 */
cnor_bool_t
cnor_fat_short_matches(const cnor_uint8_t *entry, const cnor_fat_name_t *name);

#endif /* CNOR_FAT_NAME_H */
