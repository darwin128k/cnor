/**
 * @file
 * @brief Static or discovered device description, independent of discovery format.
 */
#ifndef CNOR_DEVICE_DESCRIPTOR_H
#define CNOR_DEVICE_DESCRIPTOR_H

#include "cnor/device/resource.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"

/**
 * @brief Immutable description supplied by a trusted platform adapter.
 * Storage and all terminated strings remain readable while a driver is bound.
 */
struct cnor_device
{
    /**
     * @brief Nonzero platform-assigned identifier of the device instance.
     */
    lh_uint32_t id;
    /**
     * @brief Ordered compatible strings, most specific first.
     */
    const char *const *compatible;
    /**
     * @brief Nonzero number of compatible strings.
     */
    lh_size_t compatible_count;
    /**
     * @brief Named resource array; may be null when empty.
     */
    const cnor_resource_t *resources;
    /**
     * @brief Number of resources.
     */
    lh_size_t resource_count;
};
/**
 * @brief Alias for an immutable device description.
 */
typedef struct cnor_device cnor_device_t;

#endif /* CNOR_DEVICE_DESCRIPTOR_H */
