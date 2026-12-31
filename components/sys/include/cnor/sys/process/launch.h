/**
 * @file
 * @brief Start requested programs between scheduler intervals and record how they end.
 *
 * A running task may not change the task list of its scheduler, so a system call
 * only records a request. The kernel loop calls serve before each scheduler step;
 * serve creates the processes, cleans up the ended ones and wakes who waits for them.
 */
#ifndef CNOR_SYS_PROCESS_LAUNCH_H
#define CNOR_SYS_PROCESS_LAUNCH_H

#include "cnor/sys/process/launch/state.h"
#include "cnor/scheduler/wait.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Initialize a launcher with unused jobs.
 * @param[out] launch Writable launcher.
 * @param[in,out] scheduler Initialized borrowed scheduler.
 * @param[out] jobs Writable stable jobs, live as long as the launcher.
 * @param[in] capacity Nonzero number of jobs.
 * @param[in] start Required native process creation.
 * @param[in,out] context Borrowed state of the creation, may be NULL.
 * @return true on valid input.
 */
lh_bool_t
cnor_sys_process_launch_init(cnor_sys_process_launch_t *launch, cnor_scheduler_t *scheduler,
                             cnor_sys_process_launch_job_t *jobs, lh_usize_t capacity,
                             cnor_sys_process_launch_start_fn_t start, void *context);

/**
 * @brief Record a request to run one program.
 * @param[in,out] launch Initialized launcher.
 * @param[in] owner Non-null address that identifies the requester.
 * @param[in] path Borrowed absolute path, valid until the start or the abandonment.
 * @param[in] argument Terminated text for the program, copied; NULL means an empty one.
 * @param[in] rights Borrowed policy for the creation, valid equally long, may be NULL.
 * @return Nonzero token, or zero if the input is invalid, the argument is longer
 * than CNOR_SYS_PROCESS_LAUNCH_ARGUMENT_BYTES or no job is unused.
 *
 * May be called by a running task. Rights are checked by the caller.
 */
lh_u32_t
cnor_sys_process_launch_request(cnor_sys_process_launch_t *launch, const void *owner,
                                const char *path, const char *argument, const void *rights);

/**
 * @brief Find a job of one requester.
 * @param[in] launch Initialized launcher.
 * @param[in] owner Identity given with the request.
 * @param[in] token Untrusted token.
 * @return Borrowed read-only job, or NULL for an unknown or foreign token.
 */
const cnor_sys_process_launch_job_t *
cnor_sys_process_launch_find(const cnor_sys_process_launch_t *launch, const void *owner,
                             lh_u32_t token);

/**
 * @brief Let the running task sleep until a program of its own has ended.
 * @param[in,out] launch Initialized launcher.
 * @param[in] owner Identity given with the request.
 * @param[in] token Untrusted token.
 * @return READY if it has already ended, BLOCKED if the task must suspend now,
 * ERROR for a foreign token or without a running task.
 */
cnor_scheduler_wait_result_t
cnor_sys_process_launch_wait(cnor_sys_process_launch_t *launch, const void *owner, lh_u32_t token);

/**
 * @brief Drop the record of an ended program and free its job.
 * @param[in,out] launch Initialized launcher.
 * @param[in] owner Identity given with the request.
 * @param[in] token Untrusted token.
 * @return true if the record existed and its program had ended.
 */
lh_bool_t
cnor_sys_process_launch_forget(cnor_sys_process_launch_t *launch, const void *owner,
                               lh_u32_t token);

/**
 * @brief Give up everything that one requester has launched.
 * @param[in,out] launch Initialized launcher.
 * @param[in] owner Identity given with the requests, no longer used afterwards.
 * @return true on valid input, also if there was nothing to give up.
 *
 * May be called while a task is running. Requests are withdrawn and records of
 * ended programs dropped at once. Live programs are cancelled by the next serve.
 */
lh_bool_t
cnor_sys_process_launch_abandon(cnor_sys_process_launch_t *launch, const void *owner);

/**
 * @brief Carry out everything that is possible between two scheduler intervals.
 * @param[in,out] launch Initialized launcher.
 * @return true if nothing is left to do, false if a cleanup must be retried by
 * another call or a task is running.
 *
 * Requires the serialization of a scheduler step, including masked interrupts.
 */
lh_bool_t
cnor_sys_process_launch_serve(cnor_sys_process_launch_t *launch);

#endif /* CNOR_SYS_PROCESS_LAUNCH_H */
