/**
 * @file
 * @brief Bounded process-local file descriptor namespace.
 */
#ifndef CNOR_SYS_USER_FILE_STATE_H
#define CNOR_SYS_USER_FILE_STATE_H

#include "cnor/sys/user/file/grant.h"
#include "cnor/sys/user/file/slot.h"
#include "cnor/sys/user/file/access.h"
#include "cnor/fs/vfs.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Stable kernel-owned file table, independent from service tokens.
 */
struct cnor_sys_user_file
{
    /**
     * @brief Borrowed serialized VFS namespace.
     */
    cnor_fs_vfs_t *vfs;
    /**
     * @brief Borrowed immutable path grants.
     */
    const cnor_sys_user_file_grant_t *grants;
    /**
     * @brief Number of path grants.
     */
    lh_usize_t grant_count;
    /**
     * @brief Stable caller-owned slots.
     */
    cnor_sys_user_file_slot_t *slots;
    /**
     * @brief Slot capacity.
     */
    lh_usize_t capacity;
    /**
     * @brief Borrowed trusted copy configuration.
     */
    const cnor_sys_user_file_access_t *access;
    /**
     * @brief Next never-issued token, zero after exhaustion.
     */
    lh_u32_t next;
    /**
     * @brief Terminal detach has begun.
     */
    lh_bool_t sealed;
};
/**
 * @brief Alias for one per-process file table.
 */
typedef struct cnor_sys_user_file cnor_sys_user_file_t;

#endif /* CNOR_SYS_USER_FILE_STATE_H */
