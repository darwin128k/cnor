/**
 * @file
 * @brief Caller-owned reference to one published native service capability.
 */
#ifndef CNOR_SERVICE_LEASE_H
#define CNOR_SERVICE_LEASE_H

#include "cnor/service/capability.h"
#include "lh/core/ref/set/ref.h"

/**
 * @brief Live capability lease, initialized to zero and never copied or moved.
 * LH tracks the exact reference to the provider. The capability is borrowed
 * while that reference is live. Storage must remain stable until release.
 */
struct cnor_service_lease
{
    /**
     * @brief Reference to the immutable provider descriptor.
     */
    lh_ref_set_ref_t reference;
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
