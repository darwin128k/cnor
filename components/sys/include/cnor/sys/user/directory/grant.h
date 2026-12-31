/**
 * @file
 * @brief Trusted permission to list a directory.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_GRANT_H
#define CNOR_SYS_USER_DIRECTORY_GRANT_H

#include "lh/core/bool.h"

/**
 * @brief One directory that a process may list.
 */
struct cnor_sys_user_directory_grant
{
    /**
     * @brief Borrowed terminated canonical absolute path of the directory.
     */
    const char *path;
    /**
     * @brief Whether the grant also covers every directory below it.
     */
    lh_bool_t below;
};
/**
 * @brief Alias for one directory grant.
 */
typedef struct cnor_sys_user_directory_grant cnor_sys_user_directory_grant_t;

#endif /* CNOR_SYS_USER_DIRECTORY_GRANT_H */
