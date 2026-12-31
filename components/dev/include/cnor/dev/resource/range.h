/**
 * @file
 * @brief Address and extent of one translated device range.
 */
#ifndef CNOR_DEV_RESOURCE_RANGE_H
#define CNOR_DEV_RESOURCE_RANGE_H

#include "lh/numeric/fixed/types.h"

/**
 * @brief Nonempty byte range, not a dereferenceable pointer.
 */
struct cnor_dev_resource_range
{
    /**
     * @brief First address in the selected address domain.
     */
    lh_uint64_t base;
    /**
     * @brief Accessible extent in bytes.
     */
    lh_uint64_t size;
};
/**
 * @brief Alias for an address range.
 */
typedef struct cnor_dev_resource_range cnor_dev_resource_range_t;

#endif /* CNOR_DEV_RESOURCE_RANGE_H */
