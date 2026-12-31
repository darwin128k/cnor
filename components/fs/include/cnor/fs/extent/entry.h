/**
 * @file
 * @brief Pre-provisioned regular-file extent metadata.
 */
#ifndef CNOR_FS_EXTENT_ENTRY_H
#define CNOR_FS_EXTENT_ENTRY_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief One volatile directory entry describing a fixed nonoverlapping disk extent.
 * Path, offset, capacity and access flag are immutable while the volume is mounted.
 * The provider changes only size after a successful write.
 */
struct cnor_fs_extent_entry
{
    /**
     * @brief Borrowed canonical mount-relative pathname.
     */
    const char *path;
    /**
     * @brief First byte of the reserved extent.
     */
    lh_u64_t offset;
    /**
     * @brief Reserved capacity in bytes.
     */
    lh_u64_t capacity;
    /**
     * @brief Current file length in bytes.
     */
    lh_u64_t size;
    /**
     * @brief Whether writes to this file are allowed.
     */
    lh_bool_t writable;
};
/**
 * @brief Alias for one fixed file extent.
 */
typedef struct cnor_fs_extent_entry cnor_fs_extent_entry_t;

#endif /* CNOR_FS_EXTENT_ENTRY_H */
