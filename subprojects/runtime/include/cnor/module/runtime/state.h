/**
 * @file
 * @brief Bounded runtime lifecycle state using the existing service registry.
 */
#ifndef CNOR_MODULE_RUNTIME_STATE_H
#define CNOR_MODULE_RUNTIME_STATE_H

#include "cnor/module/descriptor.h"
#include "cnor/service/registry.h"
#include "cnor/types/boolean.h"

/**
 * @brief Independent serialized module namespace.
 */
struct cnor_module_runtime
{
    /**
     * @brief Private service registry used for module dependencies and leases.
     */
    cnor_service_registry_t registry;
    /**
     * @brief Borrowed validated boot contract, alive through all module stops.
     */
    const cnor_boot_info_t *boot;
    /**
     * @brief Reject reentrant lifecycle operations while a callback is running.
     */
    cnor_bool_t busy;
};
/**
 * @brief Alias for one runtime module namespace.
 */
typedef struct cnor_module_runtime cnor_module_runtime_t;

#endif /* CNOR_MODULE_RUNTIME_STATE_H */
