/**
 * @file
 * @brief Address and extent of one translated device range.
 */
#ifndef CNOR_DEVICE_RESOURCE_RANGE_H
#define CNOR_DEVICE_RESOURCE_RANGE_H

#include "cnor/types/numeric.h"

/**
 * @brief Nonempty byte range, not a dereferenceable pointer.
 */
struct cnor_resource_range
{
    /**
     * @brief First address in the selected address domain.
     */
    cnor_uint64_t base;
    /**
     * @brief Accessible extent in bytes.
     */
    cnor_uint64_t size;
};
/**
 * @brief Alias for an address range.
 */
typedef struct cnor_resource_range cnor_resource_range_t;

#endif /* CNOR_DEVICE_RESOURCE_RANGE_H */
