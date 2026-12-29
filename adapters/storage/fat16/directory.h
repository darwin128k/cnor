/**
 * @file
 * @brief Canonical short-name encoding and directory lookup.
 */
#ifndef CNOR_FAT16_DIRECTORY_H
#define CNOR_FAT16_DIRECTORY_H
#include "adapters/storage/fat16/fat16.h"

/**
 * @brief Encode a path component as a space-padded ASCII 8.3 name.
 * @param[in,out] path Cursor at a component, advanced past its separator.
 * @param[out] name Writable padded name bytes.
 * @return true if the entire component belongs to the supported subset.
 */
bool
cnor_fat16_short_name(const char **path, uint8_t *name);

/**
 * @brief Search a fixed root or a validated directory chain for a short name.
 * Duplicate matches are rejected rather than depending on directory order.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed root.
 * @param[in] name Normalized short name.
 * @param[out] result Complete matching directory entry.
 * @return true for one unique entry and readable directory data.
 */
bool
cnor_fat16_lookup(const cnor_fat16_t *volume, uint16_t directory, const uint8_t *name,
                  uint8_t *result);
#endif
