/**
 * @file
 * @brief Validate executable mapping extent and resolve an aligned native address.
 */
#include "lh/math/align.h"
#include "lh/math/pow2.h"
#include "lh/addr/limits.h"
#include "cnor/dev/xip.h"

lh_bool_t
cnor_dev_xip_locate(const cnor_dev_xip_t *mapping, lh_size_t offset, lh_size_t size,
                    lh_uintptr_t *address)
{
    if (!mapping || !address || !mapping->length || !lh_math_pow2_is_size(mapping->alignment) ||
        mapping->length - 1u > LH_UINTPTR_MAX - mapping->base || !size ||
        offset >= mapping->length || size > mapping->length - offset)
    {
        return LH_FALSE;
    }
    lh_uintptr_t start = mapping->base + offset;
    if (!lh_math_align_is_u64(start, mapping->alignment))
    {
        return LH_FALSE;
    }
    *address = start;
    return LH_TRUE;
}
