/**
 * @file
 * @brief Stable runtime instance for a built-in or dynamically staged descriptor.
 */
#ifndef CNOR_MODULE_RUNTIME_ENTRY_H
#define CNOR_MODULE_RUNTIME_ENTRY_H

#include "cnor/module/runtime/state.h"
#include "cnor/module/runtime/bindings.h"
#include "cnor/types/size.h"

/**
 * @brief Caller-owned lifecycle identity; never copy or move while attached.
 */
struct cnor_module_runtime_entry
{
    /**
     * @brief Owning runtime while active, null when detached.
     */
    cnor_module_runtime_t *owner;
    /**
     * @brief Borrowed ordinary module descriptor.
     */
    const cnor_module_t *module;
    /**
     * @brief Private active-module capability followed by the declared exports.
     */
    cnor_service_capability_t capabilities[CNOR_MODULE_BINDING_MAX + 1u];
    /**
     * @brief Internal stable leases for resolved imports.
     */
    cnor_service_lease_t imports[CNOR_MODULE_BINDING_MAX];
    /**
     * @brief Stable binding plan while active, null when unbound.
     */
    const cnor_module_bindings_t *bindings;
    /**
     * @brief Number of successfully acquired import leases.
     */
    cnor_size_t import_count;
    /**
     * @brief Private service node for dependency and lease tracking.
     */
    cnor_service_t service;
};
/**
 * @brief Alias for a stable module entry.
 */
typedef struct cnor_module_runtime_entry cnor_module_runtime_entry_t;

#endif /* CNOR_MODULE_RUNTIME_ENTRY_H */
