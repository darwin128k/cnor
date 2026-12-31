/**
 * @file
 * @brief Bounded launcher state shared by all processes of one scheduler.
 */
#ifndef CNOR_SYS_PROCESS_LAUNCH_STATE_H
#define CNOR_SYS_PROCESS_LAUNCH_STATE_H

#include "cnor/sys/process/launch/job.h"
#include "cnor/sys/process/launch/start.h"
#include "cnor/scheduler/state.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Launcher over caller-owned jobs.
 */
struct cnor_sys_process_launch
{
    /**
     * @brief Borrowed scheduler that runs the programs and their waiters.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Borrowed stable jobs.
     */
    cnor_sys_process_launch_job_t *jobs;
    /**
     * @brief Number of jobs.
     */
    lh_usize_t capacity;
    /**
     * @brief Native process creation.
     */
    cnor_sys_process_launch_start_fn_t start;
    /**
     * @brief Borrowed state of the native creation.
     */
    void *context;
    /**
     * @brief Next never-issued token, zero after exhaustion.
     */
    lh_u32_t next;
};
/**
 * @brief Alias for one launcher.
 */
typedef struct cnor_sys_process_launch cnor_sys_process_launch_t;

#endif /* CNOR_SYS_PROCESS_LAUNCH_STATE_H */
