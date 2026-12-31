/**
 * @file
 * @brief Safe scalar user service calls and terminal descriptor cleanup.
 */
#ifndef CNOR_USER_SERVICE_H
#define CNOR_USER_SERVICE_H

#include "cnor/user/service/state.h"
#include "cnor/syscall/request.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize fresh stable descriptor storage with trusted grants.
 * Caller serializes access with service withdrawal and process teardown.
 * @param[out] table Fresh table, never overwrite a live one.
 * @param[in,out] registry Initialized service registry.
 * @param[in] grants Immutable trusted grants, null only if count is zero.
 * @param[in] count Number of grants.
 * @param[out] slots Stable fresh slots, kept alive until terminal cleanup.
 * @param[in] capacity Nonzero bounded slot count.
 * @return true on valid initialization, false without changing storage.
 */
cnor_bool_t
cnor_user_service_init(cnor_user_service_t *table, cnor_service_registry_t *registry,
                       const cnor_user_service_grant_t *grants, cnor_size_t count,
                       cnor_user_service_slot_t *slots, cnor_size_t capacity);

/**
 * @brief Process one user open, invoke, wait or close syscall in its trusted namespace.
 * No native interface pointer or lease address is returned to the user.
 * @param[in,out] context Trusted caller service table.
 * @param[in] request Untrusted register arguments.
 * @return Scalar status and token or operation result; the authorized wait
 * may return a blocking disposition after registering the running task.
 */
cnor_syscall_result_t
cnor_user_service_call(void *context, const cnor_syscall_request_t *request);

/**
 * @brief Seal the namespace and release every outstanding lease before reclamation.
 * Retry-safe; no new calls may succeed after terminal cleanup begins.
 * @param[in,out] table Initialized caller-owned table.
 * @return true once all descriptors are released.
 */
cnor_bool_t
cnor_user_service_close_all(cnor_user_service_t *table);

#endif /* CNOR_USER_SERVICE_H */
