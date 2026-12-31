/**
 * @file
 * @brief Stable named VFS mount, independent of provider implementation.
 */
#ifndef CNOR_FS_VFS_MOUNT_H
#define CNOR_FS_VFS_MOUNT_H

#include "cnor/fs.h"

struct cnor_fs_vfs;

/**
 * @brief Caller-owned stable mount binding.
 * Name and provider descriptor remain live until successful unmount.
 */
struct cnor_fs_vfs_mount
{
    /**
     * @brief Owning VFS while attached.
     */
    struct cnor_fs_vfs *owner;
    /**
     * @brief Borrowed single path component.
     */
    const char *name;
    /**
     * @brief Borrowed initialized filesystem provider.
     */
    const cnor_fs_t *fs;
};
/**
 * @brief Alias for a named mount binding.
 */
typedef struct cnor_fs_vfs_mount cnor_fs_vfs_mount_t;

#endif /* CNOR_FS_VFS_MOUNT_H */
