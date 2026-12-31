/**
 * @file
 * @brief Stable storage of one requested program.
 */
#ifndef CNOR_SYS_PROCESS_LAUNCH_JOB_H
#define CNOR_SYS_PROCESS_LAUNCH_JOB_H

#include "cnor/sys/process/launch/status.h"
#include "cnor/process/instance/state.h"
#include "cnor/event/state.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Maximum argument bytes of one program, including the terminating zero.
 */
#ifndef CNOR_SYS_PROCESS_LAUNCH_ARGUMENT_BYTES
#    define CNOR_SYS_PROCESS_LAUNCH_ARGUMENT_BYTES 128u
#endif /* CNOR_SYS_PROCESS_LAUNCH_ARGUMENT_BYTES */

/**
 * @brief One launch job; never copied while in use, because a waiter refers to its event.
 */
struct cnor_sys_process_launch_job
{
    /**
     * @brief Current state.
     */
    cnor_sys_process_launch_status_t status;
    /**
     * @brief Nonzero token that is never issued again, zero for an unused job.
     */
    lh_u32_t token;
    /**
     * @brief Identity of the requester, NULL once it has gone.
     */
    const void *owner;
    /**
     * @brief Borrowed program path, used until the process was started.
     */
    const char *path;
    /**
     * @brief Borrowed policy of the new process, used until it was started.
     */
    const void *rights;
    /**
     * @brief Own terminated copy of the argument, readable as long as the program lives.
     */
    char argument[CNOR_SYS_PROCESS_LAUNCH_ARGUMENT_BYTES];
    /**
     * @brief Live process, NULL in every other state.
     */
    cnor_process_instance_t *instance;
    /**
     * @brief Notification of the end.
     */
    cnor_event_t event;
    /**
     * @brief Exit code of an exited program, otherwise zero.
     */
    lh_u32_t code;
};
/**
 * @brief Alias for one launch job.
 */
typedef struct cnor_sys_process_launch_job cnor_sys_process_launch_job_t;

#endif /* CNOR_SYS_PROCESS_LAUNCH_JOB_H */
