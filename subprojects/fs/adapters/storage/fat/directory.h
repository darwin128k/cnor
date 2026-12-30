/**
 * @file
 * @brief Lookup in fixed or cluster-based FAT directories.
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
#endif
