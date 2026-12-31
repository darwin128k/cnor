/**
 * @file
 * @brief Run other programs by explicit permission and learn how they ended.
 */
#ifndef CNOR_SYS_USER_PROCESS_H
#define CNOR_SYS_USER_PROCESS_H

#include "cnor/sys/user/process/state.h"
#include "cnor/syscall/request.h"
#include "cnor/syscall/result.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Bind the exact launch permissions of one process.
 * @param[out] table Stable binding, live until its process was detached.
 * @param[in,out] launch Initialized borrowed launcher.
 * @param[in] grants Borrowed immutable permissions, NULL only when count is zero.
 * @param[in] count Number of permissions with distinct canonical absolute paths.
 * @param[in] argument Borrowed terminated argument of this process, such as the
 * one given to the native creation; NULL means an empty one.
 * @param[in] access Borrowed checked user memory with reader and writer.
 * @return true on valid input.
 */
lh_bool_t
cnor_sys_user_process_init(cnor_sys_user_process_t *table, cnor_sys_process_launch_t *launch,
                           const cnor_sys_user_process_grant_t *grants, lh_usize_t count,
                           const char *argument, const cnor_user_memory_access_t *access);

/**
 * @brief Serve one launch system call of the running process.
 * @param[in,out] context Initialized binding.
 * @param[in] request Untrusted scalar request.
 * @return Scalar result; a wait may suspend the process with BLOCK.
 *
 * DENIED answers a missing permission and a token of somebody else, UNAVAILABLE
 * an exhausted launcher and the collection of a program that has not ended.
 */
cnor_syscall_result_t
cnor_sys_user_process_call(void *context, const cnor_syscall_request_t *request);

/**
 * @brief Refuse further calls and give up all programs of an ended process.
 * @param[in,out] table Initialized binding.
 * @return true on success; repeating the call is harmless.
 *
 * Belongs into the detach operation of the process. The launcher cancels the
 * programs that are still live before the next scheduler interval.
 */
lh_bool_t
cnor_sys_user_process_close_all(cnor_sys_user_process_t *table);

#endif /* CNOR_SYS_USER_PROCESS_H */
