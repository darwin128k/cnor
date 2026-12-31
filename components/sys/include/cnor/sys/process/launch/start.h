/**
 * @file
 * @brief Native creation of one process in a given storage slot.
 */
#ifndef CNOR_SYS_PROCESS_LAUNCH_START_H
#define CNOR_SYS_PROCESS_LAUNCH_START_H

#include "cnor/process/instance/state.h"
#include "lh/core/size.h"

/**
 * @brief Load a program and register it with the scheduler of the launcher.
 * @param[in,out] context Trusted owner of the native process storage.
 * @param[in] slot Index of the job, below the launcher capacity. The storage
 * selected by it is free: its previous process was reaped and unregistered.
 * @param[in] path Terminated absolute path of the program.
 * @param[in] rights Trusted policy of the new process as given with the request,
 * may be NULL.
 * @return Registered instance, or NULL when nothing was registered.
 *
 * Runs between scheduler intervals with no user address space selected. The
 * instance stays valid until the next call with the same slot. If a failed start
 * could not release its pages, the backend keeps them and retries at that call.
 */
typedef cnor_process_instance_t *(*cnor_sys_process_launch_start_fn_t)(void *context,
                                                                       lh_usize_t slot,
                                                                       const char *path,
                                                                       const void *rights);

#endif /* CNOR_SYS_PROCESS_LAUNCH_START_H */
