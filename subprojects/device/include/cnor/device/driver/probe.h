/**
 * @file
 * @brief Driver activation callback.
 */
#ifndef CNOR_DEVICE_DRIVER_PROBE_H
#define CNOR_DEVICE_DRIVER_PROBE_H

#include "cnor/device/descriptor.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize one device instance from its validated description.
 * The driver checks required resources and native limits before touching hardware.
 * On failure it must roll back its partial work and leave no live references.
 * @param[in,out] context Caller-owned per-instance state; may be null if unused.
 * @param[in] device Immutable validated description.
 * @return true on successful activation, false after complete failure cleanup.
 */
typedef cnor_bool_t (*cnor_driver_probe_fn_t)(void *context, const cnor_device_t *device);

#endif /* CNOR_DEVICE_DRIVER_PROBE_H */
