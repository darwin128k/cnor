/**
 * @file
 * @brief Explicit driver descriptor for one compatibility match.
 */
#ifndef CNOR_DEVICE_DRIVER_H
#define CNOR_DEVICE_DRIVER_H

#include "cnor/device/driver/probe.h"
#include "cnor/device/driver/remove.h"

/**
 * @brief Immutable matching and lifecycle callbacks.
 * Several descriptors may share an implementation for different compatible strings.
 */
struct cnor_driver
{
    /**
     * @brief Exact nonempty terminated compatibility string.
     */
    const char *compatible;
    /**
     * @brief Required activation callback.
     */
    cnor_driver_probe_fn_t probe;
    /**
     * @brief Required teardown callback.
     */
    cnor_driver_remove_fn_t remove;
};
/**
 * @brief Alias for a driver descriptor.
 */
typedef struct cnor_driver cnor_driver_t;

#endif /* CNOR_DEVICE_DRIVER_H */
