/**
 * @file
 * @brief Driver teardown callback.
 */
#ifndef CNOR_DEV_DRIVER_REMOVE_H
#define CNOR_DEV_DRIVER_REMOVE_H

#include "lh/core/bool.h"

/**
 * @brief Quiesce a bound device and release all references to caller-owned storage.
 * On failure the binding remains owned and may be retried; caller may not free
 * its device or context until teardown succeeds.
 * @param[in,out] context Per-instance driver state.
 * @return true when fully detached, false when cleanup must be retried.
 */
typedef lh_bool_t (*cnor_dev_driver_remove_fn_t)(void *context);

#endif /* CNOR_DEV_DRIVER_REMOVE_H */
