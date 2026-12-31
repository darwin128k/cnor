/**
 * @file
 * @brief Directories that one process may list.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_STATE_H
#define CNOR_SYS_USER_DIRECTORY_STATE_H

#include "cnor/sys/user/directory/grant.h"
#include "cnor/fs/entry.h"
#include "cnor/fs/vfs.h"
#include "cnor/user/memory/access.h"
#include "lh/core/size.h"

/**
 * @brief Borrowed listing permissions; holds nothing open between calls.
 */
struct cnor_sys_user_directory
{
    /**
     * @brief Borrowed serialized VFS namespace.
     */
    cnor_fs_vfs_t *vfs;
    /**
     * @brief Borrowed immutable permissions.
     */
    const cnor_sys_user_directory_grant_t *grants;
    /**
     * @brief Number of permissions.
     */
    lh_usize_t count;
    /**
     * @brief Checked user memory.
     */
    const cnor_user_memory_access_t *access;
    /**
     * @brief Borrowed kernel scratch, too large for a kernel stack.
     */
    cnor_fs_entry_t *entry;
};
/**
 * @brief Alias for the listing permissions of one process.
 */
typedef struct cnor_sys_user_directory cnor_sys_user_directory_t;

#endif /* CNOR_SYS_USER_DIRECTORY_STATE_H */
