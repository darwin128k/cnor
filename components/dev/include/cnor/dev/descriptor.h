/**
 * @file
 * @brief Static or discovered device description, independent of discovery format.
 */
#ifndef CNOR_DEV_DESCRIPTOR_H
#define CNOR_DEV_DESCRIPTOR_H

#include "cnor/dev/resource.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Immutable description supplied by a trusted platform adapter.
 * Storage and all terminated strings remain readable while a driver is bound.
 */
struct cnor_dev
{
    /**
     * @brief Nonzero platform-assigned identifier of the device instance.
     */
    lh_u32_t id;
    /**
     * @brief Ordered compatible strings, most specific first.
     */
    const char *const *compatible;
    /**
     * @brief Nonzero number of compatible strings.
     */
    lh_usize_t compatible_count;
    /**
     * @brief Named resource array; may be null when empty.
     */
    const cnor_dev_resource_t *resources;
    /**
     * @brief Number of resources.
     */
    lh_usize_t resource_count;
};
/**
 * @brief Alias for an immutable device description.
 */
typedef struct cnor_dev cnor_dev_t;

#endif /* CNOR_DEV_DESCRIPTOR_H */
