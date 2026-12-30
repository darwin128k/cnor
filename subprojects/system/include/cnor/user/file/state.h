/**
 * @file
 * @brief Bounded process-local file descriptor namespace.
 */
#ifndef CNOR_USER_FILE_STATE_H
#define CNOR_USER_FILE_STATE_H

#include "cnor/user/file/grant.h"
#include "cnor/user/file/slot.h"
#include "cnor/user/file/access.h"
#include "cnor/vfs.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Stable kernel-owned file table, independent from service tokens.
 */
struct cnor_user_file
{
    /**
     * @brief Borrowed serialized VFS namespace.
     */
    cnor_vfs_t *vfs;
    /**
     * @brief Borrowed immutable path grants.
     */
    const cnor_user_file_grant_t *grants;
    /**
     * @brief Number of path grants.
     */
    cnor_size_t grant_count;
    /**
     * @brief Stable caller-owned slots.
     */
    cnor_user_file_slot_t *slots;
    /**
     * @brief Slot capacity.
     */
    cnor_size_t capacity;
    /**
     * @brief Borrowed trusted copy configuration.
     */
    const cnor_user_file_access_t *access;
    /**
     * @brief Next never-issued token, zero after exhaustion.
     */
    cnor_uint32_t next;
    /**
     * @brief Terminal detach has begun.
     */
    cnor_bool_t sealed;
};
/**
 * @brief Alias for one per-process file table.
 */
typedef struct cnor_user_file cnor_user_file_t;

#endif /* CNOR_USER_FILE_STATE_H */
