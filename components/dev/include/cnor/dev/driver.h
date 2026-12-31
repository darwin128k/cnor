/**
 * @file
 * @brief Explicit driver descriptor for one compatibility match.
 */
#ifndef CNOR_DEV_DRIVER_H
#define CNOR_DEV_DRIVER_H

#include "cnor/dev/driver/probe.h"
#include "cnor/dev/driver/remove.h"

/**
 * @brief Immutable matching and lifecycle callbacks.
 * Several descriptors may share an implementation for different compatible strings.
 */
struct cnor_dev_driver
{
    /**
     * @brief Exact nonempty terminated compatibility string.
     */
    const char *compatible;
    /**
     * @brief Required activation callback.
     */
    cnor_dev_driver_probe_fn_t probe;
    /**
     * @brief Required teardown callback.
     */
    cnor_dev_driver_remove_fn_t remove;
};
/**
 * @brief Alias for a driver descriptor.
 */
typedef struct cnor_dev_driver cnor_dev_driver_t;

#endif /* CNOR_DEV_DRIVER_H */
