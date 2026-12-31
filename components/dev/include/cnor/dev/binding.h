/**
 * @file
 * @brief Bind explicitly described devices to selected drivers without allocation.
 */
#ifndef CNOR_DEV_BINDING_H
#define CNOR_DEV_BINDING_H

#include "cnor/dev/binding/state.h"
#include "cnor/dev/binding/status.h"
#include "lh/size/types.h"

/**
 * @brief Activate the unique driver matching the most specific compatible string.
 * The caller serializes access and ensures exclusive ownership of each physical
 * device across bindings. This mechanism neither discovers nor arbitrates hardware.
 * A failed probe is not silently retried with a less specific driver.
 * @param[in,out] binding Zero-initialized or successfully detached binding.
 * @param[in] device Trusted readable immutable device description.
 * @param[in] drivers Readable array of descriptor pointers; null if count is zero.
 * @param[in] count Number of candidate drivers.
 * @param[in,out] context Per-instance state supplied by the caller, possibly null.
 * @return Binding status; failed activation leaves an empty binding unchanged.
 * An occupied binding remains owned by its current driver.
 * The device, selected driver and context must outlive a successful binding.
 */
cnor_dev_binding_status_t
cnor_dev_bind(cnor_dev_binding_t *binding, const cnor_dev_t *device,
              const cnor_dev_driver_t *const *drivers, lh_size_t count, void *context);

/**
 * @brief Detach the selected driver; retryable on teardown failure.
 * No driver is invoked for an already empty binding.
 * @param[in,out] binding Initialized caller-owned binding, serialized by caller.
 * @return Binding status; on success all borrowed pointers are cleared.
 */
cnor_dev_binding_status_t
cnor_dev_unbind(cnor_dev_binding_t *binding);

#endif /* CNOR_DEV_BINDING_H */
