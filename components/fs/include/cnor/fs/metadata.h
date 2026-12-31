/**
 * @file
 * @brief Read-only metadata of one filesystem object.
 */
#ifndef CNOR_FS_METADATA_H
#define CNOR_FS_METADATA_H

#include "cnor/fs/kind.h"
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
};
/**
 * @brief Alias for one object's read-only metadata.
 */
typedef struct cnor_fs_metadata cnor_fs_metadata_t;

#endif /* CNOR_FS_METADATA_H */
