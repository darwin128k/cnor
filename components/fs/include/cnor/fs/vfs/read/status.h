/**
 * @file
 * @brief Complete file read result independent of executable formats.
 */
#ifndef CNOR_FS_VFS_READ_STATUS_H
#define CNOR_FS_VFS_READ_STATUS_H

/**
 * @brief Result of a bounded complete file read.
 */
enum cnor_fs_vfs_read_status
{
    /**
     * @brief The complete nonempty file was read.
     */
    CNOR_FS_VFS_READ_OK = 0,
    /**
     * @brief Invalid arguments, invalid size or failed initial seek.
     */
    CNOR_FS_VFS_READ_INVALID,
    /**
     * @brief A read failed or ended before the reported size.
     */
    CNOR_FS_VFS_READ_FAILED
};

/**
 * @typedef cnor_fs_vfs_read_status_t
 * @brief Complete file read status.
 */
typedef enum cnor_fs_vfs_read_status cnor_fs_vfs_read_status_t;

#endif /* CNOR_FS_VFS_READ_STATUS_H */
