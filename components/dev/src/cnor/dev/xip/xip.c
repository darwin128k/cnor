/**
 * @file
 * @brief Validate executable mapping extent and resolve an aligned native address.
 */
#include "lh/core/util/addr.h"
#include "lh/core/bit/ops.h"
#include "lh/core/math/ops.h"
#include "lh/core/addr/limits.h"
#include "cnor/dev/xip.h"

lh_bool_t
cnor_dev_xip_locate(const cnor_dev_xip_t *mapping, lh_usize_t offset, lh_usize_t size,
                    lh_uaddr_t *address)
{
    if (!mapping || !address || !mapping->length || !lh_math_is_power_of_two(mapping->alignment) ||
        mapping->length - 1u > LH_UADDR_T_MAX - mapping->base || !size ||
        offset >= mapping->length || size > mapping->length - offset)
    {
        return lh_bool_false;
    }
    lh_uaddr_t start = mapping->base + offset;
    if (!lh_addr_is_aligned(start, mapping->alignment))
    {
        return lh_bool_false;
    }
    *address = start;
    return lh_bool_true;
}
