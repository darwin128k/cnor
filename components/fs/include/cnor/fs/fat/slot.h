/**
 * @file
 * @brief Caller-owned open-file storage for the FAT provider.
 */
#ifndef CNOR_FS_FAT_SLOT_H
#define CNOR_FS_FAT_SLOT_H

#include "cnor/fs/mode.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Metadata of an open regular file.
 * Only the provider may change these fields while mounted.
 */
struct cnor_fs_fat_slot
{
    /**
     * @brief Whether this slot holds an open file.
     */
    lh_bool_t open;
    /**
     * @brief Whether bytes were written since the record was last stored.
     */
    lh_bool_t modified;
    /**
     * @brief Access granted at open time.
     */
    cnor_fs_mode_t mode;
    /**
     * @brief First data cluster, zero for an empty file.
     */
    lh_u32_t first;
    /**
     * @brief Directory entry file length in bytes.
     */
    lh_u32_t size;
    /**
     * @brief Volume offset of the directory record.
     */
    lh_u64_t record;
    /**
     * @brief Whether a write has verified the chain since it was opened or changed.
     */
    lh_bool_t verified;
    /**
     * @brief Last visited cluster, zero if no position is known.
     */
    lh_u32_t cluster;
    /**
     * @brief Zero-based place of the last visited cluster in the chain.
     */
    lh_u32_t place;
};
/**
 * @brief Alias for one open-file slot.
 */
typedef struct cnor_fs_fat_slot cnor_fs_fat_slot_t;

#endif /* CNOR_FS_FAT_SLOT_H */
