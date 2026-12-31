/**
 * @file
 * @brief Independent physical memory map validation.
 */
#include "cnor/memory/map.h"
#include "cnor/math/add.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_memory_map_validate(const cnor_memory_range_t *ranges, lh_usize_t count)
{
    lh_u64_t end = 0;
    if (!ranges || !count)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        const cnor_memory_range_t *range = &ranges[i];
        if (!range->size || range->base < end ||
            !cnor_math_add_u64(range->base, range->size, &end) ||
            range->kind < CNOR_MEMORY_AVAILABLE || range->kind > CNOR_MEMORY_DEVICE)
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}
