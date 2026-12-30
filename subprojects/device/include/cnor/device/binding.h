/**
 * @file
 * @brief Bind explicitly described devices to selected drivers without allocation.
 */
#ifndef CNOR_DEVICE_BINDING_H
#define CNOR_DEVICE_BINDING_H

#include "cnor/device/binding/state.h"
#include "cnor/device/binding/status.h"
#include "cnor/types/size.h"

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
cnor_binding_status_t
cnor_device_bind(cnor_device_binding_t *binding, const cnor_device_t *device,
                 const cnor_driver_t *const *drivers, cnor_size_t count, void *context);

/**
 * @brief Detach the selected driver; retryable on teardown failure.
 * No driver is invoked for an already empty binding.
 * @param[in,out] binding Initialized caller-owned binding, serialized by caller.
 * @return Binding status; on success all borrowed pointers are cleared.
 */
cnor_binding_status_t
cnor_device_unbind(cnor_device_binding_t *binding);

#endif /* CNOR_DEVICE_BINDING_H */
