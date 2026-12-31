/**
 * @file
 * @brief Launch permissions and argument of one process.
 */
#ifndef CNOR_SYS_USER_PROCESS_STATE_H
#define CNOR_SYS_USER_PROCESS_STATE_H

#include "cnor/sys/user/process/grant.h"
#include "cnor/sys/process/launch/state.h"
#include "cnor/user/memory/access.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Stable per-process binding to the shared launcher; its address is the owner identity.
 */
struct cnor_sys_user_process
{
    /**
     * @brief Borrowed launcher, NULL before initialization.
     */
    cnor_sys_process_launch_t *launch;
    /**
     * @brief Borrowed immutable permissions.
     */
    const cnor_sys_user_process_grant_t *grants;
    /**
     * @brief Number of permissions.
     */
    lh_usize_t count;
    /**
     * @brief Borrowed terminated argument of this process.
     */
    const char *argument;
    /**
     * @brief Checked user memory.
     */
    const cnor_user_memory_access_t *access;
    /**
     * @brief Terminal detach has begun.
     */
    lh_bool_t sealed;
};
/**
 * @brief Alias for the launch permissions of one process.
 */
typedef struct cnor_sys_user_process cnor_sys_user_process_t;

#endif /* CNOR_SYS_USER_PROCESS_STATE_H */
