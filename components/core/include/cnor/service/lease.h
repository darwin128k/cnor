/**
 * @file
 * @brief Caller-owned reference to one published native service capability.
 */
#ifndef CNOR_SERVICE_LEASE_H
#define CNOR_SERVICE_LEASE_H

#include "cnor/service/capability.h"
#include "lh/core/numeric/fixed/types.h"

struct cnor_service_registry;

/**
 * @brief Intrusive live lease, initialized to zero and never copied or moved.
 * All fields are owned by the registry mechanism. Storage must remain alive
 * and at the same address until the lease is successfully released.
 */
struct cnor_service_lease
{
    /**
     * @brief Owning registry while acquired, otherwise null.
     */
    struct cnor_service_registry *registry;
    /**
     * @brief Next live lease, internal to the registry.
     */
    struct cnor_service_lease *next;
    /**
     * @brief Service identity held by this lease.
     */
    lh_u32_t id;
    /**
     * @brief Borrowed selected capability while acquired.
     */
    const cnor_service_capability_t *capability;
};
/**
 * @brief Alias for a service capability lease.
 */
typedef struct cnor_service_lease cnor_service_lease_t;

#endif /* CNOR_SERVICE_LEASE_H */
