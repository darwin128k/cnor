/**
 * @file
 * @brief Caller-owned device binding state.
 */
#ifndef CNOR_DEV_BINDING_STATE_H
#define CNOR_DEV_BINDING_STATE_H

#include "cnor/dev/driver.h"
#include "lh/core/bool.h"

/**
 * @brief One serialized binding, initially zero-initialized.
 * Fields belong to the mechanism, not the driver or application.
 */
struct cnor_dev_binding
{
    /**
     * @brief Borrowed descriptor of the device currently owned, or null.
     */
    const cnor_dev_t *device;
    /**
     * @brief Borrowed selected driver, or null when unbound.
     */
    const cnor_dev_driver_t *driver;
    /**
     * @brief Borrowed caller-owned per-instance driver state.
     */
    void *context;
    /**
     * @brief Lifecycle callback executing; recursive operations are rejected.
     */
    lh_bool_t busy;
};
/**
 * @brief Alias for a device binding.
 */
typedef struct cnor_dev_binding cnor_dev_binding_t;

#endif /* CNOR_DEV_BINDING_STATE_H */
