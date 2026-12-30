/**
 * @file
 * @brief Canonical component names for both FAT short aliases and VFAT long names.
 */
#ifndef CNOR_FAT_NAME_H
#define CNOR_FAT_NAME_H
#include "adapters/storage/fat/format.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief One validated path component in UTF-16 units and optional ASCII 8.3 form.
 */
struct cnor_fat_name
{
    /**
     * @brief Folded UTF-16 units of the requested name.
     */
    uint16_t units[CNOR_FAT_LFN_MAX];
    /**
     * @brief Number of meaningful UTF-16 units.
     */
    size_t count;
    /**
     * @brief Whether an ASCII 8.3 alias can represent the name.
     */
    bool short_valid;
    /**
     * @brief Space-padded ASCII short alias when representable.
     */
    uint8_t short_name[CNOR_FAT_NAME_BYTES];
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
uint16_t
cnor_fat_fold(uint16_t unit);

/**
 * @brief Decode a valid UTF-8 component without allocation or locale dependencies.
 * @param[in,out] path Cursor at a component, advanced past its separator on success.
 * @param[out] name Validated name, including an alias when possible.
 * @return true for a supported canonical name at most 255 UTF-16 units long.
 */
bool
cnor_fat_name_parse(const char **path, cnor_fat_name_t *name);

/**
 * @brief Match an ordinary live short directory entry.
 * @param[in] entry Readable complete directory entry.
 * @param[in] name Validated requested name.
 * @return true for an exact match of the normalized 8.3 alias.
 */
bool
cnor_fat_short_matches(const uint8_t *entry, const cnor_fat_name_t *name);
#endif
