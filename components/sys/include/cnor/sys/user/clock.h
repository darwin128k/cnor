/**
 * @file
 * @brief Let a process read the wall clock.
 */
#ifndef CNOR_SYS_USER_CLOCK_H
#define CNOR_SYS_USER_CLOCK_H

#include "cnor/sys/user/clock/state.h"
#include "cnor/syscall/request.h"
#include "cnor/syscall/result.h"
#include "lh/core/bool.h"

/**
 * @brief Bind the clock of one process.
 * @param[out] binding Writable binding.
 * @param[in] clock Borrowed clock with its callback, or NULL to refuse every call.
 * @param[in] access Borrowed checked user memory with its writer.
 * @return true on valid input.
 */
lh_bool_t
cnor_sys_user_clock_init(cnor_sys_user_clock_t *binding, const cnor_fs_clock_t *clock,
                         const cnor_user_memory_access_t *access);

/**
 * @brief Serve one clock system call of the running process.
 * @param[in,out] context Initialized binding.
 * @param[in] request Untrusted scalar request.
 * @return Scalar result.
 */
cnor_syscall_result_t
cnor_sys_user_clock_call(void *context, const cnor_syscall_request_t *request);

#endif /* CNOR_SYS_USER_CLOCK_H */
