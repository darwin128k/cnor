/**
 * @file
 * @brief Immutable trusted grant policy for one user process.
 */
#ifndef CNOR_USER_SERVICE_GRANT_H
#define CNOR_USER_SERVICE_GRANT_H

#include "cnor/user/service/invoke.h"
#include "cnor/user/service/wait.h"
#include "cnor/types/numeric.h"

/**
 * @brief One allowed operation on one versioned native service.
 * Grant IDs are assigned by the trusted process creator, never by the user.
 */
struct cnor_user_service_grant
{
    /**
     * @brief Nonzero process-local grant ID.
     */
    cnor_uint32_t id;
    /**
     * @brief Published service identity.
     */
    cnor_uint32_t service;
    /**
     * @brief Exact native capability name.
     */
    const char *contract;
    /**
     * @brief Exact capability version.
     */
    cnor_uint32_t version;
    /**
     * @brief Only operation callable through the resulting handle.
     */
    cnor_user_service_invoke_fn_t invoke;
    /**
     * @brief Borrowed trusted operation context.
     */
    void *context;
    /**
     * @brief Optional explicitly authorized readiness wait operation.
     */
    cnor_user_service_wait_fn_t wait;
};
/**
 * @brief Alias for one grant policy.
 */
typedef struct cnor_user_service_grant cnor_user_service_grant_t;

#endif /* CNOR_USER_SERVICE_GRANT_H */
