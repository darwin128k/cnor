/**
 * @file
 * @brief Read-only metadata of one filesystem object.
 */
#ifndef CNOR_FS_METADATA_H
#define CNOR_FS_METADATA_H

#include "cnor/fs/kind.h"
#include "lh/core/datetime.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Metadata that every filesystem can report without opening the object.
 */
struct cnor_fs_metadata
{
    /**
     * @brief Kind of the object.
     */
    cnor_fs_kind_t kind;
    /**
     * @brief Length of a regular file in bytes; zero for a directory.
     */
    lh_u64_t size;
    /**
     * @brief Time of the last change with every field in its range, all zero if unknown.
     * It follows the clock of whoever made the change; no time zone is known.
     */
    lh_datetime_t written;
};
/**
 * @brief Alias for one object's read-only metadata.
 */
typedef struct cnor_fs_metadata cnor_fs_metadata_t;

/**
 * @brief Describe an object whose time is unknown.
 * @param[out] metadata Writable metadata, completely overwritten.
 * @param[in] kind Kind of the object.
 * @param[in] size Length of a regular file in bytes, zero for a directory.
 */
void
cnor_fs_metadata_set(cnor_fs_metadata_t *metadata, cnor_fs_kind_t kind, lh_u64_t size);

#endif /* CNOR_FS_METADATA_H */
