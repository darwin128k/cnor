/**
 * @file
 * @brief Independent physical memory map validation.
 */
#include "cnor/memory/map.h"

bool
cnor_memory_map_validate(const cnor_memory_range_t *ranges, size_t count)
{
    uint64_t end = 0;
    if (!ranges || !count)
    {
        return false;
    }
    for (size_t i = 0; i < count; ++i)
    {
        const cnor_memory_range_t *range = &ranges[i];
        if (!range->size || range->base < end || range->size > UINT64_MAX - range->base ||
            range->kind < CNOR_MEMORY_AVAILABLE || range->kind > CNOR_MEMORY_DEVICE)
        {
            return false;
        }
        end = range->base + range->size;
    }
    return true;
}
