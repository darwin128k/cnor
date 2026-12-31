/**
 * @file
 * @brief Independent physical memory map validation.
 */
#include "cnor/memory/map.h"
#include "lh/math.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"

lh_bool_t
cnor_memory_map_validate(const cnor_memory_range_t *ranges, lh_size_t count)
{
    lh_uint64_t end = 0;
    if (!ranges || !count)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < count; ++i)
    {
        const cnor_memory_range_t *range = &ranges[i];
        if (!range->size || range->base < end || !lh_math_add_u64(range->base, range->size, &end) ||
            range->kind < CNOR_MEMORY_AVAILABLE || range->kind > CNOR_MEMORY_DEVICE)
        {
            return LH_FALSE;
        }
    }
    return LH_TRUE;
}
