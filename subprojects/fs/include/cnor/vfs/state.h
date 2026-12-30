/**
 * @file
 * @brief Bounded caller-owned virtual filesystem mount namespace.
 */
#ifndef CNOR_VFS_STATE_H
#define CNOR_VFS_STATE_H

#include "cnor/vfs/file.h"
#include "cnor/types/size.h"

/**
 * @brief Independent VFS namespace with explicit mount and open-file lifetimes.
 */
struct cnor_vfs
{
    /**
     * @brief Borrowed stable array of mount pointers.
     */
    cnor_vfs_mount_t **mounts;
    /**
     * @brief Array capacity.
     */
    cnor_size_t capacity;
    /**
     * @brief Number of mounted providers.
     */
    cnor_size_t count;
    /**
     * @brief Intrusive list of live open files.
     */
    cnor_vfs_file_t *files;
};
/**
 * @brief Alias for one VFS namespace.
 */
typedef struct cnor_vfs cnor_vfs_t;

#endif /* CNOR_VFS_STATE_H */
