/**
 * @file
 * @brief Runtime activation and lease-checked shutdown of ordinary module contracts.
 */
#ifndef CNOR_MODULE_RUNTIME_H
#define CNOR_MODULE_RUNTIME_H

#include "cnor/module/runtime/entry.h"
#include "cnor/service/status.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Identity of the private active-module capability.
 */
#ifndef CNOR_MODULE_RUNTIME_CONTRACT
#    define CNOR_MODULE_RUNTIME_CONTRACT "cnor.module.active"

#endif /* CNOR_MODULE_RUNTIME_CONTRACT */

/**
 * @brief Initialize an empty runtime with independent caller-owned storage.
 * @param[out] runtime Fresh or fully drained runtime.
 * @param[out] slots Stable storage for service descriptor pointers.
 * @param[in] capacity Nonzero slot count.
 * @param[in] boot Validated boot contract retained until the last shutdown.
 * @return true on successful initialization.
 */
cnor_bool_t
cnor_module_runtime_init(cnor_module_runtime_t *runtime, const cnor_service_t **slots,
                         cnor_size_t capacity, const cnor_boot_info_t *boot);

/**
 * @brief Report unused runtime module slots.
 * @param[in] runtime Initialized serialized namespace.
 * @return Number of unused slots, or zero when invalid or busy.
 */
cnor_size_t
cnor_module_runtime_available(const cnor_module_runtime_t *runtime);

/**
 * @brief Validate a detached module's exact ABI binding plan.
 * @param[in] id Nonzero prospective module identity.
 * @param[in] bindings Trusted readable plan, null when unbound.
 * @return true for valid declarations and empty import slots.
 */
cnor_bool_t
cnor_module_runtime_bindings_valid(cnor_uint32_t id, const cnor_module_bindings_t *bindings);

/**
 * @brief Activate an ordinary module after all its declared dependencies are active.
 * The same descriptor can be supplied by a static or file-loaded implementation.
 * Lifecycle callbacks are serialized and may not reenter this runtime.
 * @param[in,out] runtime Initialized serialized namespace.
 * @param[in,out] entry Stable zero-initialized or detached instance storage.
 * @param[in] module Immutable descriptor and state retained until shutdown.
 * @return Explicit lifecycle status; a failing start is rolled back.
 */
cnor_status_t
cnor_module_runtime_start(cnor_module_runtime_t *runtime, cnor_module_runtime_entry_t *entry,
                          const cnor_module_t *module);

/**
 * @brief Activate a module with exact-version service imports and exports.
 * Imports are resolved before start and retained through stop.
 * Advertised exports become accessible only after successful start.
 * @param[in,out] runtime Initialized serialized namespace.
 * @param[in,out] entry Stable detached instance storage.
 * @param[in] module Ordinary immutable module descriptor.
 * @param[in,out] bindings Stable plan with distinct, initially empty import slots, or null.
 * @return Explicit lifecycle status, including CNOR_DEPENDENCY for incompatible imports.
 */
cnor_status_t
cnor_module_runtime_start_bound(cnor_module_runtime_t *runtime, cnor_module_runtime_entry_t *entry,
                                const cnor_module_t *module,
                                const cnor_module_bindings_t *bindings);

/**
 * @brief Acquire an exported capability with an exact contract and version.
 * The resulting lease prevents provider shutdown until release.
 * @param[in,out] runtime Initialized runtime namespace.
 * @param[in] id Provider module identity.
 * @param[in] contract Nonempty terminated contract name.
 * @param[in] version Exact nonzero version.
 * @param[in,out] lease Stable empty or released service lease.
 * @return Explicit service acquisition status.
 */
cnor_service_status_t
cnor_module_runtime_acquire_service(cnor_module_runtime_t *runtime, cnor_uint32_t id,
                                    const char *contract, cnor_uint32_t version,
                                    cnor_service_lease_t *lease);

/**
 * @brief Stop an active module only after all dependents and leases are withdrawn.
 * @param[in,out] entry Exact stable active instance.
 * @return CNOR_OK after shutdown, CNOR_BUSY if still referenced.
 */
cnor_status_t
cnor_module_runtime_stop(cnor_module_runtime_entry_t *entry);

/**
 * @brief Acquire one active module descriptor through its lifetime lease.
 * @param[in,out] runtime Initialized namespace.
 * @param[in] id Module identity.
 * @param[in,out] lease Stable zero-initialized or released lease.
 * @return true when the active module is pinned.
 */
cnor_bool_t
cnor_module_runtime_acquire(cnor_module_runtime_t *runtime, cnor_uint32_t id,
                            cnor_service_lease_t *lease);

/**
 * @brief Access a module descriptor while its active lease remains live.
 * Only the runtime itself invokes lifecycle callbacks; consumers hold a lease
 * for the full lifetime of any module-owned pointer or callable interface.
 * @param[in] lease Live module lease.
 * @return Borrowed descriptor or null for a non-module or stale lease.
 */
const cnor_module_t *
cnor_module_runtime_descriptor(const cnor_service_lease_t *lease);

/**
 * @brief Release a live module lease.
 * @param[in,out] runtime The owning module namespace.
 * @param[in,out] lease Stable lease storage.
 * @return true after successful release or when already empty.
 */
cnor_bool_t
cnor_module_runtime_release(cnor_module_runtime_t *runtime, cnor_service_lease_t *lease);

#endif /* CNOR_MODULE_RUNTIME_H */
