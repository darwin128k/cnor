/**
 * @file
 * @brief Optional bounded transactional runtime dependency resolution.
 */
#ifndef CNOR_MODULE_RESOLVER_H
#define CNOR_MODULE_RESOLVER_H

#include "cnor/module/resolver/state.h"
#include "cnor/module/source.h"
#include "cnor/module/image/signed/verifier.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Validate a reachable graph, then activate it in dependency order.
 * Plain dependencies and versioned imports are resolved together. Active
 * prerequisites are leased, not restarted; an already active root is rejected.
 * Cycles, missing nodes, incompatible interfaces and capacity fail before
 * activation. Each signed image must exactly match its trusted identity,
 * signer, dependency and binding plan before staging.
 * Caller serializes the whole operation; callbacks may not reenter it.
 * @param[in,out] resolver Stable zero-initialized or fully drained transaction.
 * @param[in,out] runtime Initialized serialized namespace.
 * @param[in,out] slots Stable zero-initialized or previously drained slot array.
 * @param[in] capacity Number of available slots.
 * @param[in] specs Trusted immutable node array, borrowed during load.
 * Referenced descriptors, contexts and binding plans remain live through unload.
 * @param[in] count Number of graph specifications.
 * @param[in] root Nonzero identity of the requested root.
 * @param[in] source Complete-image source, null for entirely built-in graph.
 * @param[out] scratch Exclusive disjoint image buffer, null for built-in only.
 * @param[in] bytes Buffer capacity in bytes.
 * @param[in] verifier Trusted verifier, null for entirely built-in graph.
 * @return Original failure after rollback, or busy/release failure if cleanup remains.
 */
cnor_status_t
cnor_module_resolver_load(cnor_module_resolver_t *resolver, cnor_module_runtime_t *runtime,
                          cnor_module_resolver_slot_t *slots, lh_usize_t capacity,
                          const cnor_module_resolver_spec_t *specs, lh_usize_t count, lh_u32_t root,
                          const cnor_module_source_t *source, lh_u8_t *scratch, lh_usize_t bytes,
                          const cnor_module_verifier_t *verifier);

/**
 * @brief Undo only owned activations in reverse dependency order.
 * Stop on busy or release failure; keep all remaining ownership for retry.
 * Preexisting providers are only unleased after all owned nodes are released.
 * @param[in,out] resolver Stable owned or already drained transaction.
 * @return CNOR_OK after full drain, or explicit retryable failure.
 */
cnor_status_t
cnor_module_resolver_unload(cnor_module_resolver_t *resolver);

#endif /* CNOR_MODULE_RESOLVER_H */
