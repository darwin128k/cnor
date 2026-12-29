/**
 * @file
 * @brief Stable runtime instance for a built-in or dynamically staged descriptor.
 */
#ifndef CNOR_MODULE_RUNTIME_ENTRY_H
#define CNOR_MODULE_RUNTIME_ENTRY_H
#include "cnor/module/runtime/state.h"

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
     * @brief Private capability borrowing the module descriptor.
     */
    cnor_service_capability_t capability;
    /**
     * @brief Private service node for dependency and lease tracking.
     */
    cnor_service_t service;
};
/**
 * @brief Alias for a stable module entry.
 */
typedef struct cnor_module_runtime_entry cnor_module_runtime_entry_t;
#endif
