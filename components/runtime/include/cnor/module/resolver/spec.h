/**
 * @file
 * @brief Trusted runtime module dependency and activation description.
 */
#ifndef CNOR_MODULE_RESOLVER_SPEC_H
#define CNOR_MODULE_RESOLVER_SPEC_H

#include "cnor/module/image/backend.h"
#include "cnor/module/runtime/bindings.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief Trusted immutable node in a runtime activation graph.
 * Exactly one activation kind is selected: built-in or signed native image.
 * Plain dependencies and imports are both edges of the graph.
 */
struct cnor_module_resolver_spec
{
    /**
     * @brief Nonzero module identity.
     */
    cnor_uint32_t id;
    /**
     * @brief Immutable ordered plain dependency IDs, null when empty.
     */
    const cnor_uint32_t *
        requires;
    /**
     * @brief Plain dependency count.
     */
    cnor_size_t requires_count;
    /**
     * @brief Stable native ABI binding plan, null for unbound modules.
     */
    const cnor_module_bindings_t *bindings;
    /**
     * @brief Built-in descriptor, null for signed image.
     */
    const cnor_module_t *builtin;
    /**
     * @brief Trusted nonempty source locator for signed image, null for built-in.
     */
    const char *locator;
    /**
     * @brief Required signing algorithm, zero for built-in.
     */
    cnor_uint32_t algorithm;
    /**
     * @brief Required key identity, zero for built-in.
     */
    cnor_uint32_t key;
    /**
     * @brief Exclusive native staging backend, null for built-in.
     */
    const cnor_module_image_backend_t *backend;
    /**
     * @brief Trusted native module context, unused for built-in.
     */
    void *context;
};
/**
 * @brief Alias for one trusted module graph node.
 */
typedef struct cnor_module_resolver_spec cnor_module_resolver_spec_t;

#endif /* CNOR_MODULE_RESOLVER_SPEC_H */
