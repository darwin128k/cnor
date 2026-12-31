/**
 * @file
 * @brief Let a process read and print through explicitly given console directions.
 */
#ifndef CNOR_USER_CONSOLE_H
#define CNOR_USER_CONSOLE_H

#include "cnor/user/console/state.h"
#include "cnor/syscall/request.h"
#include "cnor/syscall/result.h"
#include "lh/core/bool.h"

/**
 * @brief Check a console binding before the process starts.
 * @param[in] console Complete binding, live until the process ends.
 * @return true if every given direction has all the parts that it needs.
 */
lh_bool_t
cnor_user_console_valid(const cnor_user_console_t *console);

/**
 * @brief Serve one console system call of the running process.
 * @param[in,out] context Valid binding.
 * @param[in] request Untrusted scalar request.
 * @return Scalar result; a wait may suspend the process with BLOCK.
 *
 * A direction that was not given and a bad user range answer DENIED. The user
 * range is checked before any byte is taken from the console.
 */
cnor_syscall_result_t
cnor_user_console_call(void *context, const cnor_syscall_request_t *request);

#endif /* CNOR_USER_CONSOLE_H */
