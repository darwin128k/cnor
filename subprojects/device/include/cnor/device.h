/**
 * @file
 * @brief Describe hardware without depending on firmware, bus or driver code.
 */
#ifndef CNOR_DEVICE_H
#define CNOR_DEVICE_H

#include "cnor/device/descriptor.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Validate device identity, compatibility and resource names.
 * @param[in] device Trusted readable description and borrowed arrays.
 * @return true for nonempty unique compatible strings and valid named resources.
 */
cnor_bool_t
cnor_device_validate(const cnor_device_t *device);

/**
 * @brief Find an exact compatibility string in preference order.
 * @param[in] device Validated device description.
 * @param[in] compatible Nonempty terminated compatibility string.
 * @return Zero-based preference rank, or SIZE_MAX when absent or invalid.
 */
cnor_size_t
cnor_device_compatible_rank(const cnor_device_t *device, const char *compatible);

/**
 * @brief Find a named resource of the specified kind.
 * @param[in] device Validated device description.
 * @param[in] kind Required resource kind.
 * @param[in] name Nonempty terminated resource name.
 * @return Borrowed resource pointer, or null if absent or invalid.
 */
const cnor_resource_t *
cnor_device_resource(const cnor_device_t *device, cnor_resource_kind_t kind, const char *name);

#endif /* CNOR_DEVICE_H */
