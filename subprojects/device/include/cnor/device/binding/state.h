/**
 * @file
 * @brief Caller-owned device binding state.
 */
#ifndef CNOR_DEVICE_BINDING_STATE_H
#define CNOR_DEVICE_BINDING_STATE_H

#include "cnor/device/driver.h"
#include "cnor/types/boolean.h"

/**
 * @brief One serialized binding, initially zero-initialized.
 * Fields belong to the mechanism, not the driver or application.
 */
struct cnor_device_binding
{
    /**
     * @brief Borrowed descriptor of the device currently owned, or null.
     */
    const cnor_device_t *device;
    /**
     * @brief Borrowed selected driver, or null when unbound.
     */
    const cnor_driver_t *driver;
    /**
     * @brief Borrowed caller-owned per-instance driver state.
     */
    void *context;
    /**
     * @brief Lifecycle callback executing; recursive operations are rejected.
     */
    cnor_bool_t busy;
};
/**
 * @brief Alias for a device binding.
 */
typedef struct cnor_device_binding cnor_device_binding_t;

#endif /* CNOR_DEVICE_BINDING_STATE_H */
