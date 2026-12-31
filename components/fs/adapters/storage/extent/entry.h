/**
 * @file
 * @brief Pre-provisioned regular-file extent metadata.
 */
#ifndef CNOR_EXTENT_ENTRY_H
#define CNOR_EXTENT_ENTRY_H

#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief One volatile directory entry describing a fixed nonoverlapping disk extent.
 * Path, offset, capacity and access flag are immutable while the volume is mounted.
 * The provider changes only size after a successful write.
 */
struct cnor_extent_entry
{
    /**
     * @brief Borrowed canonical mount-relative pathname.
     */
    const char *path;
    /**
     * @brief First byte of the reserved extent.
     */
    cnor_uint64_t offset;
    /**
     * @brief Reserved capacity in bytes.
     */
    cnor_uint64_t capacity;
    /**
     * @brief Current file length in bytes.
     */
    cnor_uint64_t size;
    /**
     * @brief Whether writes to this file are allowed.
     */
    cnor_bool_t writable;
};
/**
 * @brief Alias for one fixed file extent.
 */
typedef struct cnor_extent_entry cnor_extent_entry_t;

#endif /* CNOR_EXTENT_ENTRY_H */
