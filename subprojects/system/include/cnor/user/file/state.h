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
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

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
    size_t grant_count;
    /**
     * @brief Stable caller-owned slots.
     */
    cnor_user_file_slot_t *slots;
    /**
     * @brief Slot capacity.
     */
    size_t capacity;
    /**
     * @brief Borrowed trusted copy configuration.
     */
    const cnor_user_file_access_t *access;
    /**
     * @brief Next never-issued token, zero after exhaustion.
     */
    uint32_t next;
    /**
     * @brief Terminal detach has begun.
     */
    bool sealed;
};
/**
 * @brief Alias for one per-process file table.
 */
typedef struct cnor_user_file cnor_user_file_t;
#endif
