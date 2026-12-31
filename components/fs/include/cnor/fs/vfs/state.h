/**
 * @file
 * @brief Bounded caller-owned virtual filesystem mount namespace.
 */
#ifndef CNOR_FS_VFS_STATE_H
#define CNOR_FS_VFS_STATE_H

#include "cnor/fs/vfs/file.h"
#include "lh/core/size.h"

/**
 * @brief Independent VFS namespace with explicit mount and open-file lifetimes.
 */
struct cnor_fs_vfs
{
    /**
     * @brief Borrowed stable array of mount pointers.
     */
    cnor_fs_vfs_mount_t **mounts;
    /**
     * @brief Array capacity.
     */
    lh_usize_t capacity;
    /**
     * @brief Number of mounted providers.
     */
    lh_usize_t count;
    /**
     * @brief Intrusive list of live open files.
     */
    cnor_fs_vfs_file_t *files;
};
/**
 * @brief Alias for one VFS namespace.
 */
typedef struct cnor_fs_vfs cnor_fs_vfs_t;

#endif /* CNOR_FS_VFS_STATE_H */
