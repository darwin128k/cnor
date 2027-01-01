/**
 * @file
 * @brief Wall clock that one process may read.
 */
#ifndef CNOR_SYS_USER_CLOCK_STATE_H
#define CNOR_SYS_USER_CLOCK_STATE_H

#include "cnor/fs/clock.h"
#include "cnor/user/memory/access.h"

/**
 * @brief Borrowed clock of one process.
 */
struct cnor_sys_user_clock
{
    /**
     * @brief Serialized clock, NULL for a process without the permission.
     */
    const cnor_fs_clock_t *clock;
    /**
     * @brief Checked user memory with its writer.
     */
    const cnor_user_memory_access_t *access;
};
/**
 * @brief Alias for the clock of one process.
 */
typedef struct cnor_sys_user_clock cnor_sys_user_clock_t;

#endif /* CNOR_SYS_USER_CLOCK_STATE_H */
