/**
 * @file
 * @brief Describe hardware without depending on firmware, bus or driver code.
 */
#ifndef CNOR_DEV_H
#define CNOR_DEV_H

#include "cnor/dev/descriptor.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Validate device identity, compatibility and resource names.
 * @param[in] device Trusted readable description and borrowed arrays.
 * @return true for nonempty unique compatible strings and valid named resources.
 */
lh_bool_t
cnor_dev_validate(const cnor_dev_t *device);

/**
 * @brief Find an exact compatibility string in preference order.
 * @param[in] device Validated device description.
 * @param[in] compatible Nonempty terminated compatibility string.
 * @return Zero-based preference rank, or SIZE_MAX when absent or invalid.
 */
lh_usize_t
cnor_dev_compatible_rank(const cnor_dev_t *device, const char *compatible);

/**
 * @brief Find a named resource of the specified kind.
 * @param[in] device Validated device description.
 * @param[in] kind Required resource kind.
 * @param[in] name Nonempty terminated resource name.
 * @return Borrowed resource pointer, or null if absent or invalid.
 */
const cnor_dev_resource_t *
cnor_dev_find_resource(const cnor_dev_t *device, cnor_dev_resource_kind_t kind, const char *name);

#endif /* CNOR_DEV_H */
