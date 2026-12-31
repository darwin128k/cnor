/**
 * @file
 * @brief Life of one requested program, from the request to its recorded end.
 */
#ifndef CNOR_SYS_PROCESS_LAUNCH_STATUS_H
#define CNOR_SYS_PROCESS_LAUNCH_STATUS_H

/**
 * @brief State of one launch job.
 */
enum cnor_sys_process_launch_status
{
    /**
     * @brief The job slot is unused.
     */
    CNOR_SYS_PROCESS_LAUNCH_FREE = 0,
    /**
     * @brief Requested; the process does not exist yet.
     */
    CNOR_SYS_PROCESS_LAUNCH_REQUESTED,
    /**
     * @brief The process is registered with the scheduler and has not ended.
     */
    CNOR_SYS_PROCESS_LAUNCH_LIVE,
    /**
     * @brief The program ended by itself; its exit code is recorded.
     */
    CNOR_SYS_PROCESS_LAUNCH_EXITED,
    /**
     * @brief A memory fault ended the program.
     */
    CNOR_SYS_PROCESS_LAUNCH_FAULTED,
    /**
     * @brief The kernel cancelled the program.
     */
    CNOR_SYS_PROCESS_LAUNCH_CANCELLED,
    /**
     * @brief The program could not be started, or its execution backend failed.
     */
    CNOR_SYS_PROCESS_LAUNCH_FAILED
};
/**
 * @brief Alias for the state of one launch job.
 */
typedef enum cnor_sys_process_launch_status cnor_sys_process_launch_status_t;

#endif /* CNOR_SYS_PROCESS_LAUNCH_STATUS_H */
