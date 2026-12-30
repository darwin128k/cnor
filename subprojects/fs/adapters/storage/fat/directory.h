/**
 * @file
 * @brief Lookup in fixed or cluster-based FAT directories.
 */
#ifndef CNOR_FAT_DIRECTORY_H
#define CNOR_FAT_DIRECTORY_H
#include "adapters/storage/fat/fat.h"
#include "adapters/storage/fat/name.h"

/**
 * @brief Search a fixed root or a finite directory chain for a unique filename.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] name Validated component.
 * @param[out] result Complete matching directory entry.
 * @return true for one unique entry and readable directory data.
 */
bool
cnor_fat_lookup(const cnor_fat_t *volume, uint32_t directory, const cnor_fat_name_t *name,
                uint8_t *result);
#endif
