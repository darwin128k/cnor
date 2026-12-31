/**
 * @file
 * @brief Trusted operation bridge for an explicitly granted native capability.
 */
#ifndef CNOR_USER_SERVICE_INVOKE_H
#define CNOR_USER_SERVICE_INVOKE_H

#include "cnor/syscall/result.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Invoke one kernel-selected operation on a leased provider.
 * The bridge validates the untrusted scalar before using the capability.
 * @param[in,out] context Trusted grant-specific caller state.
 * @param[in] provider Live native capability interface.
 * @param[in] argument Untrusted scalar from the running process.
 * @return Scalar status and result with a return disposition.
 */
typedef cnor_syscall_result_t (*cnor_user_service_invoke_fn_t)(void *context, const void *provider,
                                                               lh_u32_t argument);

#endif /* CNOR_USER_SERVICE_INVOKE_H */
