/**
 * @file
 * @brief Trusted file access policy by path.
 */
#ifndef CNOR_SYS_USER_FILE_GRANT_H
#define CNOR_SYS_USER_FILE_GRANT_H

#include "cnor/fs/mode.h"
#include "lh/core/bool.h"

/**
 * @brief One granted canonical absolute path and the access to it.
 */
struct cnor_sys_user_file_grant
{
    /**
     * @brief Borrowed terminated trusted pathname.
     */
    const char *path;
    /**
     * @brief Maximum access allowed by this grant.
     */
    cnor_fs_mode_t mode;
    /**
     * @brief Whether the path is a directory and the grant covers everything below it.
     * Otherwise it covers exactly this file.
     */
    lh_bool_t below;
};
/**
 * @brief Alias for one pathname grant.
 */
typedef struct cnor_sys_user_file_grant cnor_sys_user_file_grant_t;

#endif /* CNOR_SYS_USER_FILE_GRANT_H */
