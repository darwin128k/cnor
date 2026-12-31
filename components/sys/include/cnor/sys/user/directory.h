/**
 * @file
 * @brief List explicitly permitted directories from a process.
 */
#ifndef CNOR_SYS_USER_DIRECTORY_H
#define CNOR_SYS_USER_DIRECTORY_H

#include "cnor/sys/user/directory/grant.h"
#include "cnor/sys/user/directory/state.h"
#include "cnor/syscall/request.h"
#include "cnor/syscall/result.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Bind the permitted directories of one process.
 * @param[out] table Writable binding.
 * @param[in,out] vfs Initialized borrowed namespace.
 * @param[in] grants Borrowed permissions with canonical absolute paths,
 * NULL only when count is zero.
 * @param[in] count Number of permissions.
 * @param[in] access Borrowed checked user memory with reader and writer.
 * @param[out] entry Borrowed writable scratch, exclusive during a call.
 * @return true on valid input.
 */
lh_bool_t
cnor_sys_user_directory_init(cnor_sys_user_directory_t *table, cnor_fs_vfs_t *vfs,
                             const cnor_sys_user_directory_grant_t *grants, lh_usize_t count,
                             const cnor_user_memory_access_t *access, cnor_fs_entry_t *entry);

/**
 * @brief Serve one directory system call of the running process.
 * @param[in,out] context Initialized binding.
 * @param[in] request Untrusted scalar request.
 * @return Scalar result with the length of the name.
 */
cnor_syscall_result_t
cnor_sys_user_directory_call(void *context, const cnor_syscall_request_t *request);

#endif /* CNOR_SYS_USER_DIRECTORY_H */
