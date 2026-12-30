/**
 * @file
 * @brief Stable bounded transaction for runtime dependency resolution.
 */
#ifndef CNOR_MODULE_RESOLVER_STATE_H
#define CNOR_MODULE_RESOLVER_STATE_H

#include "cnor/module/resolver/slot.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Caller-owned resolution transaction; initialize to zero.
 * All fields belong to the resolver. Do not copy or move while owned.
 */
struct cnor_module_resolver
{
    /**
     * @brief Stable identity while graph ownership is retained.
     */
    struct cnor_module_resolver *self;
    /**
     * @brief True while an operation is executing.
     */
    cnor_bool_t busy;
    /**
     * @brief Borrowed serialized runtime namespace.
     */
    cnor_module_runtime_t *runtime;
    /**
     * @brief Caller-provided stable graph storage.
     */
    cnor_module_resolver_slot_t *slots;
    /**
     * @brief Number of reachable discovered nodes.
     */
    cnor_size_t count;
    /**
     * @brief Maximum available node count.
     */
    cnor_size_t capacity;
    /**
     * @brief Number of new nodes assigned topological sequence numbers.
     */
    cnor_size_t ordered;
};
/**
 * @brief Alias for one resolution transaction.
 */
typedef struct cnor_module_resolver cnor_module_resolver_t;

#endif /* CNOR_MODULE_RESOLVER_STATE_H */
