/**
 * @file
 * @brief Validate executable mapping extent and resolve an aligned native address.
 */
#include "cnor/xip.h"

cnor_bool_t
cnor_xip_locate(const cnor_xip_t *mapping, cnor_size_t offset, cnor_size_t size,
                cnor_uintptr_t *address)
{
    if (!mapping || !address || !mapping->length || !mapping->alignment ||
        (mapping->alignment & (mapping->alignment - 1u)) ||
        mapping->length - 1u > CNOR_UINTPTR_MAX - mapping->base || !size ||
        offset >= mapping->length || size > mapping->length - offset)
    {
        return CNOR_FALSE;
    }
    cnor_uintptr_t start = mapping->base + offset;
    if (start & (mapping->alignment - 1u))
    {
        return CNOR_FALSE;
    }
    *address = start;
    return CNOR_TRUE;
}
