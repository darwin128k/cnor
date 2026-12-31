/**
 * @file
 * @brief Explicit versioned service imports and exports for any runtime module.
 */
#ifndef CNOR_MODULE_RUNTIME_BINDINGS_H
#define CNOR_MODULE_RUNTIME_BINDINGS_H

#include "cnor/service/capability.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief Maximum capability imports or exports per bound module.
 */
#ifndef CNOR_MODULE_BINDING_MAX
#    define CNOR_MODULE_BINDING_MAX 8u

#endif /* CNOR_MODULE_BINDING_MAX */
#if CNOR_MODULE_BINDING_MAX < 1u || CNOR_MODULE_BINDING_MAX > 32u
#    error "CNOR module binding capacity must be between 1 and 32"

#endif /* CNOR_MODULE_BINDING_MAX < 1u || CNOR_MODULE_BINDING_MAX > 32u */

/**
 * @brief Exact identity of a required native service interface.
 */
struct cnor_module_import
{
    /**
     * @brief Provider module's nonzero service ID.
     */
    cnor_uint32_t provider;
    /**
     * @brief Namespaced contract name, terminated and kept stable.
     */
    const char *contract;
    /**
     * @brief Required exact interface ABI version.
     */
    cnor_uint32_t version;
};
/**
 * @brief Alias for one import declaration.
 */
typedef struct cnor_module_import cnor_module_import_t;

/**
 * @brief Caller-owned binding plan shared by built-in and file-loaded modules.
 * Storage and exported interface objects remain stable until shutdown.
 * The runtime fills imports in declaration order before start and clears them
 * after stop or failed activation. The plan itself and the declaration arrays
 * are immutable while attached; only the runtime writes the import slots. The module may use them only during its lifetime.
 */
struct cnor_module_bindings
{
    /**
     * @brief Immutable import declarations, null when empty.
     */
    const cnor_module_import_t *imports;
    /**
     * @brief Number of required capabilities.
     */
    cnor_size_t import_count;
    /**
     * @brief Writable array of import_count interface pointers, initially null.
     */
    const void **interfaces;
    /**
     * @brief Immutable advertised capability descriptors, null when empty.
     */
    const cnor_service_capability_t *exports;
    /**
     * @brief Number of provided capabilities.
     */
    cnor_size_t export_count;
};
/**
 * @brief Alias for one stable module binding plan.
 */
typedef struct cnor_module_bindings cnor_module_bindings_t;

#endif /* CNOR_MODULE_RUNTIME_BINDINGS_H */
