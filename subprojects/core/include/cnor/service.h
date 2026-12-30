/**
 * @file
 * @brief Publish and acquire optional native services through a common contract.
 */
#ifndef CNOR_SERVICE_H
#define CNOR_SERVICE_H

#include "cnor/service/registry.h"
#include "cnor/service/status.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize an empty registry with caller-owned storage.
 * @param[out] registry Writable fresh or fully drained registry.
 * @param[out] slots Writable array of descriptor pointers, borrowed for its lifetime.
 * @param[in] capacity Nonzero number of available slots.
 * @return true on valid initialization, false without changing registry otherwise.
 */
cnor_bool_t
cnor_service_init(cnor_service_registry_t *registry, const cnor_service_t **slots,
                  cnor_size_t capacity);

/**
 * @brief Publish a fully initialized service whose dependencies are present.
 * Caller serializes all registry operations and capability use against teardown.
 * Descriptor metadata is immutable and borrowed until withdrawal.
 * @param[in,out] registry Initialized registry.
 * @param[in] service Readable descriptor and arrays with stable storage.
 * @return Publication status; no side effects on failure.
 */
cnor_service_status_t
cnor_service_publish(cnor_service_registry_t *registry, const cnor_service_t *service);

/**
 * @brief Withdraw a service before its provider quiesces or frees resources.
 * Refuses withdrawal while any child, explicit dependent or lease exists.
 * @param[in,out] registry Initialized registry, serialized by caller.
 * @param[in] id Nonzero service identifier.
 * @return Withdrawal status, preserving publication on failure.
 */
cnor_service_status_t
cnor_service_withdraw(cnor_service_registry_t *registry, cnor_uint32_t id);

/**
 * @brief Enumerate child identities in increasing ID order, without exposing pointers.
 * The caller may start with after equal to zero; roots have parent zero.
 * Enumeration is not a snapshot across registry mutations.
 * @param[in] registry Initialized registry, serialized by caller.
 * @param[in] parent Parent identifier, zero for roots.
 * @param[in] after Last returned identifier or zero.
 * @param[out] id Writable result, unchanged if no child is found.
 * @return true if another child exists, false otherwise.
 */
cnor_bool_t
cnor_service_child(const cnor_service_registry_t *registry, cnor_uint32_t parent,
                   cnor_uint32_t after, cnor_uint32_t *id);

/**
 * @brief Acquire an exact named and versioned capability from a published service.
 * The caller must not copy, move or reinitialize a live lease.
 * @param[in,out] registry Initialized registry, serialized by caller.
 * @param[in] id Nonzero published service identity.
 * @param[in] contract Nonempty terminated contract name.
 * @param[in] version Nonzero exact version.
 * @param[in,out] lease Stable zero-initialized or previously released lease.
 * @return Acquisition status; no existing lease is modified on failure.
 */
cnor_service_status_t
cnor_service_acquire(cnor_service_registry_t *registry, cnor_uint32_t id, const char *contract,
                     cnor_uint32_t version, cnor_service_lease_t *lease);

/**
 * @brief Access a capability's typed interface through its live lease.
 * Caller casts only to the native type identified by the acquired name and version.
 * No pointer obtained here may be retained after release.
 * @param[in] lease Live lease, serialized against release; null is invalid.
 * @return Borrowed interface pointer, null if not acquired.
 */
const void *
cnor_service_interface(const cnor_service_lease_t *lease);

/**
 * @brief End a capability acquisition and clear its caller-owned lease.
 * @param[in,out] lease Stable initialized lease, serialized by caller.
 * @return true if released or already empty, false for null or untracked lease.
 */
cnor_bool_t
cnor_service_release(cnor_service_lease_t *lease);

#endif /* CNOR_SERVICE_H */
