/**
 * @file
 * @brief Stable caller-owned open file with private sequential cursor.
 */
#ifndef CNOR_FS_VFS_FILE_H
#define CNOR_FS_VFS_FILE_H

#include "cnor/fs/vfs/mount.h"
#include "lh/numeric/fixed/types.h"

/**
 * @brief Intrusive live open file, initially zero and never copied.
 */
struct cnor_fs_vfs_file
{
    /**
     * @brief Owning mount while open.
     */
    cnor_fs_vfs_mount_t *mount;
    /**
     * @brief Next open file in its owning VFS.
     */
    struct cnor_fs_vfs_file *next;
    /**
     * @brief Native provider-local cookie, not exposed to user code.
     */
    lh_uint32_t cookie;
    /**
     * @brief Current byte cursor.
     */
    lh_uint64_t position;
    /**
     * @brief Granted access mode.
     */
    cnor_fs_mode_t mode;
};
/**
 * @brief Alias for one tracked open file.
 */
typedef struct cnor_fs_vfs_file cnor_fs_vfs_file_t;

#endif /* CNOR_FS_VFS_FILE_H */
