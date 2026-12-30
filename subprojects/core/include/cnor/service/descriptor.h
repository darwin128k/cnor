/**
 * @file
 * @brief Base service descriptor, independent of concrete interfaces or devices.
 */
#ifndef CNOR_SERVICE_DESCRIPTOR_H
#define CNOR_SERVICE_DESCRIPTOR_H

#include "cnor/service/capability.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief Immutable service identity, parent, dependencies and capabilities.
 * The owner retains all descriptor storage until successful withdrawal.
 * Parent and required service IDs refer only to already published services.
 */
struct cnor_service
{
    /**
     * @brief Nonzero registry-local service identifier.
     */
    cnor_uint32_t id;
    /**
     * @brief Provider service ID, or zero for a root service.
     */
    cnor_uint32_t parent;
    /**
     * @brief Additional required service IDs; null if empty.
     */
    const cnor_uint32_t *
        requires;
    /**
     * @brief Number of additional requirements.
     */
    cnor_size_t requires_count;
    /**
     * @brief Advertised capability array; null if this service has none.
     */
    const cnor_service_capability_t *capabilities;
    /**
     * @brief Number of advertised capabilities.
     */
    cnor_size_t capability_count;
};
/**
 * @brief Alias for the base service descriptor.
 */
typedef struct cnor_service cnor_service_t;

#endif /* CNOR_SERVICE_DESCRIPTOR_H */
