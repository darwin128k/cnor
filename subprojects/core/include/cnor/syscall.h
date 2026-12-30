/**
 * @file
 * @brief Architecture-independent system call dispatch.
 */
#ifndef CNOR_SYSCALL_H
#define CNOR_SYSCALL_H

#include "cnor/syscall/state.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize a dispatcher with a unique, immutable handler table.
 * @param[out] calls Writable dispatcher.
 * @param[in] entries Borrowed immutable entries, NULL only when count is zero.
 * @param[in] count Number of entries.
 * @return true on valid input, false for duplicate or missing handlers.
 */
cnor_bool_t
cnor_syscall_init(cnor_syscall_t *calls, const cnor_syscall_entry_t *entries, cnor_size_t count);

/**
 * @brief Dispatch an untrusted request through a trusted caller context.
 * @param[in,out] calls Initialized dispatcher, serialized on the current CPU.
 * @param[in,out] context Trusted kernel caller context.
 * @param[in] request Untrusted scalar request.
 * @return A handler result or an explicit unsupported/denied result.
 */
cnor_syscall_result_t
cnor_syscall_dispatch(cnor_syscall_t *calls, void *context, const cnor_syscall_request_t *request);

#endif /* CNOR_SYSCALL_H */
