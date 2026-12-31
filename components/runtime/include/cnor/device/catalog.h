/**
 * @file
 * @brief Optional trusted catalog for automatic runtime driver selection.
 */
#ifndef CNOR_DEVICE_CATALOG_H
#define CNOR_DEVICE_CATALOG_H

#include "cnor/device/catalog/entry.h"
#include "cnor/device/catalog/source.h"
#include "cnor/device/catalog/state.h"
#include "cnor/device/catalog/status.h"
#include "cnor/module/image/signed/verifier.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

/**
 * @brief Select the unique entry with the most specific exact compatible match.
 * The catalog and device description are trusted immutable caller-owned data.
 * @param[in] device Validated device description.
 * @param[in] entries Readable catalog array, null when empty.
 * @param[in] count Number of entries.
 * @param[out] selected Borrowed selected entry, unchanged on failure.
 * @return Selection status; no source access or callbacks occur.
 */
cnor_device_catalog_status_t
cnor_device_catalog_select(const cnor_device_t *device, const cnor_device_catalog_entry_t *entries,
                           lh_size_t count, const cnor_device_catalog_entry_t **selected);

/**
 * @brief Find, authenticate, activate and bind a driver for one device.
 * The caller serializes access, owns this physical device exclusively, and
 * provides stable exclusive native code, module context and exact ABI bindings
 * in each trusted catalog entry. Selection itself does not access these pointers.
 * Callbacks must not reenter this catalog or mutate its runtime or source buffer.
 * No built-in drivers are modified and no unsigned or less-specific fallback occurs.
 * The selected catalog entry determines the allowed module, algorithm and signer.
 * @param[in,out] instance Stable zero-initialized or successfully detached instance.
 * @param[in,out] runtime Initialized serialized module runtime.
 * @param[in] device Immutable trusted device description, live through detach.
 * @param[in] entries Immutable trusted catalog array, null when empty.
 * @param[in] count Number of entries.
 * @param[in] source Complete-image source adapter.
 * @param[out] scratch Exclusive disjoint buffer, not retained beyond this call.
 * @param[in] capacity Buffer capacity in bytes.
 * @param[in] verifier Trusted signature verification policy.
 * @param[in,out] driver_context Trusted per-device state, live through detach.
 * @return Explicit result. Cleanup failure retains ownership for retry.
 */
cnor_device_catalog_status_t
cnor_device_catalog_attach(cnor_device_catalog_binding_t *instance, cnor_module_runtime_t *runtime,
                           const cnor_device_t *device, const cnor_device_catalog_entry_t *entries,
                           lh_size_t count, const cnor_device_catalog_source_t *source,
                           lh_uint8_t *scratch, lh_size_t capacity,
                           const cnor_module_verifier_t *verifier, void *driver_context);

/**
 * @brief Select a signed driver and activate its trusted dependency graph before binding.
 * The selected graph root must exactly match the catalog rule. The resolver
 * owns only newly activated modules and pins already active prerequisites.
 * @param[in,out] instance Stable detached device binding.
 * @param[in,out] runtime Initialized serialized runtime.
 * @param[in] device Immutable trusted device description, live through detach.
 * @param[in] entries Trusted immutable device catalog.
 * @param[in] count Number of catalog entries.
 * @param[in,out] resolver Stable detached dependency transaction, live through detach.
 * @param[in,out] slots Stable zero-initialized or drained resolver storage.
 * @param[in] slot_count Number of available resolver slots.
 * @param[in] specs Trusted graph specifications, borrowed during load.
 * @param[in] spec_count Number of graph specifications.
 * @param[in] source Complete-image source adapter.
 * @param[out] scratch Exclusive disjoint image buffer.
 * @param[in] capacity Buffer capacity in bytes.
 * @param[in] verifier Trusted signature verifier.
 * @param[in,out] driver_context Trusted per-device state, live through detach.
 * @return Explicit result; pending teardown is retained for retry.
 */
cnor_device_catalog_status_t
cnor_device_catalog_attach_resolved(cnor_device_catalog_binding_t *instance,
                                    cnor_module_runtime_t *runtime, const cnor_device_t *device,
                                    const cnor_device_catalog_entry_t *entries, lh_size_t count,
                                    cnor_module_resolver_t *resolver,
                                    cnor_module_resolver_slot_t *slots, lh_size_t slot_count,
                                    const cnor_module_resolver_spec_t *specs, lh_size_t spec_count,
                                    const cnor_device_catalog_source_t *source, lh_uint8_t *scratch,
                                    lh_size_t capacity, const cnor_module_verifier_t *verifier,
                                    void *driver_context);

/**
 * @brief Quiesce the device, release the driver lease and unload its owned module.
 * Failed device removal retains the lease. External leases may defer module unload.
 * @param[in,out] instance Stable owned or already detached instance.
 * @return Explicit outcome; retry busy or cleanup failures without freeing state.
 */
cnor_device_catalog_status_t
cnor_device_catalog_detach(cnor_device_catalog_binding_t *instance);

#endif /* CNOR_DEVICE_CATALOG_H */
