/**
 * @file
 * @brief Caller-owned stable dependency graph and activation storage.
 */
#ifndef CNOR_MODULE_RESOLVER_SLOT_H
#define CNOR_MODULE_RESOLVER_SLOT_H

#include "cnor/module/image.h"
#include "cnor/module/resolver/spec.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"

/**
 * @brief One stable graph node, initially zero and never moved while owned.
 */
struct cnor_module_resolver_slot
{
    /**
     * @brief Graph node identity.
     */
    cnor_uint32_t id;
    /**
     * @brief Trusted specification for newly activated node, null for borrowed node.
     */
    const cnor_module_resolver_spec_t *spec;
    /**
     * @brief Nonzero topological activation sequence, zero before ordering.
     */
    cnor_size_t sequence;
    /**
     * @brief Lease of a preexisting active module, never stopped by this resolver.
     */
    cnor_service_lease_t borrowed;
    /**
     * @brief Owned built-in activation.
     */
    cnor_module_runtime_entry_t entry;
    /**
     * @brief Owned dynamically staged activation.
     */
    cnor_module_image_t image;
};
/**
 * @brief Alias for one stable resolver slot.
 */
typedef struct cnor_module_resolver_slot cnor_module_resolver_slot_t;

#endif /* CNOR_MODULE_RESOLVER_SLOT_H */
