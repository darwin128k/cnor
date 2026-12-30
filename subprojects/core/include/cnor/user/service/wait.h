/**
 * @file
 * @brief Trusted wait operation for an explicitly granted native capability.
 */
#ifndef CNOR_USER_SERVICE_WAIT_H
#define CNOR_USER_SERVICE_WAIT_H

#include "cnor/syscall/result.h"

/**
 * @brief Register readiness waiting atomically with the syscall suspension boundary.
 * @param[in,out] context Trusted grant-specific waiting state.
 * @param[in] provider Leased native capability interface.
 * @return RETURN for ready or denied, BLOCK with success only after registration.
 */
typedef cnor_syscall_result_t (*cnor_user_service_wait_fn_t)(void *context, const void *provider);

#endif /* CNOR_USER_SERVICE_WAIT_H */
