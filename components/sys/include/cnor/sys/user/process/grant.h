/**
 * @file
 * @brief Trusted permission to run one exact program.
 */
#ifndef CNOR_SYS_USER_PROCESS_GRANT_H
#define CNOR_SYS_USER_PROCESS_GRANT_H

/**
 * @brief One program that a process may run, and what that program may do itself.
 */
struct cnor_sys_user_process_grant
{
    /**
     * @brief Borrowed terminated canonical absolute pathname.
     */
    const char *path;
    /**
     * @brief Borrowed policy of the new process, handed to the native creation as
     * it is; may be NULL. The new process inherits nothing from its parent.
     */
    const void *rights;
};
/**
 * @brief Alias for one permission to run a program.
 */
typedef struct cnor_sys_user_process_grant cnor_sys_user_process_grant_t;

#endif /* CNOR_SYS_USER_PROCESS_GRANT_H */
