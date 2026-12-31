/**
 * @file
 * @brief Trusted exact-path file access policy.
 */
#ifndef CNOR_SYS_USER_FILE_GRANT_H
#define CNOR_SYS_USER_FILE_GRANT_H

#include "cnor/fs/mode.h"

/**
 * @brief One explicitly granted canonical absolute file path and maximum access.
 */
struct cnor_sys_user_file_grant
{
    /**
     * @brief Borrowed terminated trusted pathname.
     */
    const char *path;
    /**
     * @brief Maximum allowed access mode.
     */
    cnor_fs_mode_t mode;
};
/**
 * @brief Alias for one pathname grant.
 */
typedef struct cnor_sys_user_file_grant cnor_sys_user_file_grant_t;

#endif /* CNOR_SYS_USER_FILE_GRANT_H */
