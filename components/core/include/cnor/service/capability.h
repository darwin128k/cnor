/**
 * @file
 * @brief A versioned, typed native interface advertised by a service.
 */
#ifndef CNOR_SERVICE_CAPABILITY_H
#define CNOR_SERVICE_CAPABILITY_H

#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Immutable contract identity and a borrowed interface object.
 * The contract name and exact version identify the C type of the object.
 * This is a trusted native interface, not a user-mode pointer or syscall ABI.
 */
struct cnor_service_capability
{
    /**
     * @brief Nonempty terminated namespaced contract name.
     */
    const char *contract;
    /**
     * @brief Nonzero exact interface version.
     */
    lh_u32_t version;
    /**
     * @brief Readable typed interface object, kept alive while published.
     */
    const void *interface;
};
/**
 * @brief Alias for a versioned capability.
 */
typedef struct cnor_service_capability cnor_service_capability_t;

#endif /* CNOR_SERVICE_CAPABILITY_H */
