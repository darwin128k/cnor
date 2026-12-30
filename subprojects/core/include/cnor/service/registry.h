/**
 * @file
 * @brief Caller-owned bounded registry with no global singleton.
 */
#ifndef CNOR_SERVICE_REGISTRY_H
#define CNOR_SERVICE_REGISTRY_H

#include "cnor/service/descriptor.h"
#include "cnor/service/lease.h"
#include "cnor/types/size.h"

/**
 * @brief Serialized registry state; callers must use its operations.
 */
struct cnor_service_registry
{
    /**
     * @brief Borrowed array of published descriptor pointers.
     */
    const cnor_service_t **slots;
    /**
     * @brief Number of available slots.
     */
    cnor_size_t capacity;
    /**
     * @brief Number of currently occupied slots.
     */
    cnor_size_t count;
    /**
     * @brief Intrusive list of acquired leases in caller-owned storage.
     */
    cnor_service_lease_t *leases;
};
/**
 * @brief Alias for the service registry.
 */
typedef struct cnor_service_registry cnor_service_registry_t;

#endif /* CNOR_SERVICE_REGISTRY_H */
