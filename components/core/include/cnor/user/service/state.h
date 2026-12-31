/**
 * @file
 * @brief Bounded caller-owned service descriptors for a single process lifetime.
 */
#ifndef CNOR_USER_SERVICE_STATE_H
#define CNOR_USER_SERVICE_STATE_H

#include "cnor/user/service/slot.h"
#include "cnor/service/registry.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Private descriptor namespace and grant policy.
 * All storage, including every live lease, stays fixed until terminal detach.
 */
struct cnor_user_service
{
    /**
     * @brief Trusted borrowed service registry.
     */
    cnor_service_registry_t *registry;
    /**
     * @brief Immutable grants borrowed until terminal detach.
     */
    const cnor_user_service_grant_t *grants;
    /**
     * @brief Count of grants.
     */
    cnor_size_t grant_count;
    /**
     * @brief Stable caller-owned slot storage.
     */
    cnor_user_service_slot_t *slots;
    /**
     * @brief Number of available slots.
     */
    cnor_size_t capacity;
    /**
     * @brief Next never-issued token; zero after exhaustion.
     */
    cnor_uint32_t next;
    /**
     * @brief Terminal detach has begun; no further calls permitted.
     */
    cnor_bool_t sealed;
};
/**
 * @brief Alias for a per-process service descriptor namespace.
 */
typedef struct cnor_user_service cnor_user_service_t;

#endif /* CNOR_USER_SERVICE_STATE_H */
