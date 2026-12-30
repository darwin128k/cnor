/**
 * @file
 * @brief Independent physical memory map validation.
 */
#include "cnor/memory/map.h"
#include "cnor/math.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_memory_map_validate(const cnor_memory_range_t *ranges, cnor_size_t count)
{
    cnor_uint64_t end = 0;
    if (!ranges || !count)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        const cnor_memory_range_t *range = &ranges[i];
        if (!range->size || range->base < end ||
            !cnor_math_add_u64(range->base, range->size, &end) ||
            range->kind < CNOR_MEMORY_AVAILABLE || range->kind > CNOR_MEMORY_DEVICE)
        {
            return CNOR_FALSE;
        }
    }
    return CNOR_TRUE;
}
