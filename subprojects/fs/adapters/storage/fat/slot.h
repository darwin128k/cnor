/**
 * @file
 * @brief Caller-owned open-file storage for the FAT provider.
 */
#ifndef CNOR_FAT_SLOT_H
#define CNOR_FAT_SLOT_H

#include "cnor/fs/mode.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Metadata of an open regular file.
 * Only the provider may change these fields while mounted.
 */
struct cnor_fat_slot
{
    /**
     * @brief Whether this slot holds an open file.
     */
    cnor_bool_t open;
    /**
     * @brief Access granted at open time.
     */
    cnor_fs_mode_t mode;
    /**
     * @brief First data cluster, zero for an empty file.
     */
    cnor_uint32_t first;
    /**
     * @brief Directory entry file length in bytes.
     */
    cnor_uint32_t size;
};
/**
 * @brief Alias for one open-file slot.
 */
typedef struct cnor_fat_slot cnor_fat_slot_t;

#endif /* CNOR_FAT_SLOT_H */
