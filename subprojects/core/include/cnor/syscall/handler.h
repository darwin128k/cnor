/**
 * @file
 * @brief System call handler contract.
 */
#ifndef CNOR_SYSCALL_HANDLER_H
#define CNOR_SYSCALL_HANDLER_H

#include "cnor/syscall/request.h"
#include "cnor/syscall/result.h"

/**
 * @brief Execute an operation on behalf of the trusted caller context.
 * @param[in,out] context Kernel-owned caller state, not a user pointer.
 * @param[in] request Normalized scalar arguments, untrusted.
 * @return Normalized result and requested disposition.
 */
typedef cnor_syscall_result_t (*cnor_syscall_handler_fn_t)(void *context,
                                                           const cnor_syscall_request_t *request);

#endif /* CNOR_SYSCALL_HANDLER_H */
