/**
 * @file
 * @brief Stable caller-owned open file with private sequential cursor.
 */
#ifndef CNOR_VFS_FILE_H
#define CNOR_VFS_FILE_H

#include "cnor/vfs/mount.h"
#include "cnor/types/numeric.h"

/**
 * @brief Intrusive live open file, initially zero and never copied.
 */
struct cnor_vfs_file
{
    /**
     * @brief Owning mount while open.
     */
    cnor_vfs_mount_t *mount;
    /**
     * @brief Next open file in its owning VFS.
     */
    struct cnor_vfs_file *next;
    /**
     * @brief Native provider-local cookie, not exposed to user code.
     */
    cnor_uint32_t cookie;
    /**
     * @brief Current byte cursor.
     */
    cnor_uint64_t position;
    /**
     * @brief Granted access mode.
     */
    cnor_fs_mode_t mode;
};
/**
 * @brief Alias for one tracked open file.
 */
typedef struct cnor_vfs_file cnor_vfs_file_t;

#endif /* CNOR_VFS_FILE_H */
