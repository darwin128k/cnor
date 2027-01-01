/**
 * @file
 * @brief Optional user file syscalls using explicit access and validated memory.
 */
#ifndef CNOR_SYS_USER_FILE_H
#define CNOR_SYS_USER_FILE_H

#include "cnor/sys/user/file/state.h"
#include "cnor/syscall/request.h"
#include "cnor/syscall/result.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Initialize fresh stable descriptor slots and immutable path policy.
 * All operations are serialized with the caller's active root and VFS teardown.
 * @param[out] table Fresh table; never overwrite a live one.
 * @param[in,out] vfs Live VFS namespace.
 * @param[in] grants Borrowed immutable pathname grants, null only for zero count.
 * @param[in] count Number of grants.
 * @param[out] slots Stable fresh native file storage.
 * @param[in] capacity Nonzero slot count.
 * @param[in] access Live trusted user-copy and scratch binding.
 * @return true on valid initialization.
 */
lh_bool_t
cnor_sys_user_file_init(cnor_sys_user_file_t *table, cnor_fs_vfs_t *vfs,
                        const cnor_sys_user_file_grant_t *grants, lh_usize_t count,
                        cnor_sys_user_file_slot_t *slots, lh_usize_t capacity,
                        const cnor_sys_user_file_access_t *access);

/**
 * @brief Execute an untrusted file syscall in the trusted caller namespace.
 * A path is accessible as soon as one grant allows the requested access to it.
 * CREATE, RESIZE, REMOVE, MKDIR and RENAME need write access and a provider with these
 * operations. RENAME also needs read access to the old path: the contents may become
 * readable under the new one.
 * @param[in,out] context Initialized caller-owned file table.
 * @param[in] request Normalized scalar arguments.
 * @return Common status and scalar token, size or transfer count.
 */
cnor_syscall_result_t
cnor_sys_user_file_call(void *context, const cnor_syscall_request_t *request);

/**
 * @brief Seal the table and retry-safely close all open files before reclamation.
 * @param[in,out] table Initialized stable file table.
 * @return true once all native files have closed.
 */
lh_bool_t
cnor_sys_user_file_close_all(cnor_sys_user_file_t *table);

#endif /* CNOR_SYS_USER_FILE_H */
