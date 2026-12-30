/**
 * @file
 * @brief First-fit allocation from caller-supplied physical page state.
 */
#include "cnor/memory/physical.h"
#include "cnor/memory/map.h"
#include "cnor/math.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Determine if a complete page is inside usable RAM.
 * @param[in] config Valid allocator configuration.
 * @param[in] base Inclusive page base.
 * @param[in] end Exclusive page end.
 * @return true if one available map range covers the entire page.
 */
static cnor_bool_t
available(const cnor_physical_config_t *config, cnor_uint64_t base, cnor_uint64_t end)
{
    for (cnor_size_t i = 0; i < config->map_count; ++i)
    {
        const cnor_memory_range_t *range = &config->map[i];
        if (range->base > base)
        {
            break;
        }
        if (range->kind == CNOR_MEMORY_AVAILABLE && range->base <= base &&
            end <= range->base + range->size)
        {
            return CNOR_TRUE;
        }
    }
    return CNOR_FALSE;
}

/**
 * @brief Determine if any reservation overlaps a physical page.
 * @param[in] config Valid allocator configuration.
 * @param[in] base Inclusive page base.
 * @param[in] end Exclusive page end.
 * @return true if any byte is reserved.
 */
static cnor_bool_t
excluded(const cnor_physical_config_t *config, cnor_uint64_t base, cnor_uint64_t end)
{
    for (cnor_size_t i = 0; i < config->reserved_count; ++i)
    {
        const cnor_memory_span_t *span = &config->reserved[i];
        if (base < span->base + span->size && span->base < end)
        {
            return CNOR_TRUE;
        }
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_physical_init(cnor_physical_t *state, cnor_physical_page_t *pages, cnor_size_t capacity,
                   const cnor_physical_config_t *config)
{
    cnor_uint32_t shift;
    if (!state || !pages || !config || !cnor_math_pow2_shift_u32(config->page_size, &shift) ||
        !config->arena.size ||
        !cnor_math_range_u64(CNOR_UINT64_MAX, config->arena.base, config->arena.size) ||
        (config->arena.base & (config->page_size - 1u)) ||
        (config->arena.size & (config->page_size - 1u)) ||
        (config->reserved_count && !config->reserved) ||
        !cnor_memory_map_validate(config->map, config->map_count))
    {
        return CNOR_FALSE;
    }

    cnor_uint64_t count = config->arena.size >> shift;
    if (count > capacity)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < config->reserved_count; ++i)
    {
        const cnor_memory_span_t *span = &config->reserved[i];
        if (!span->size || !cnor_math_range_u64(CNOR_UINT64_MAX, span->base, span->size))
        {
            return CNOR_FALSE;
        }
    }

    for (cnor_size_t i = 0; i < (cnor_size_t)count; ++i)
    {
        cnor_uint64_t base = config->arena.base + ((cnor_uint64_t)i << shift);
        cnor_uint64_t end = base + config->page_size;
        pages[i] = available(config, base, end) && !excluded(config, base, end)
                       ? CNOR_PHYSICAL_FREE
                       : CNOR_PHYSICAL_UNAVAILABLE;
    }
    state->arena = config->arena;
    state->page_shift = shift;
    state->pages = pages;
    state->page_count = (cnor_size_t)count;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_physical_allocate(cnor_physical_t *state, cnor_uint64_t *address)
{
    if (!state || !address)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < state->page_count; ++i)
    {
        if (state->pages[i] == CNOR_PHYSICAL_FREE)
        {
            state->pages[i] = CNOR_PHYSICAL_ALLOCATED;
            *address = state->arena.base + ((cnor_uint64_t)i << state->page_shift);
            return CNOR_TRUE;
        }
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_physical_release(cnor_physical_t *state, cnor_uint64_t address)
{
    if (!state || address < state->arena.base)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t offset = address - state->arena.base;
    cnor_uint64_t index = offset >> state->page_shift;
    if (offset >= state->arena.size || (index << state->page_shift) != offset ||
        state->pages[(cnor_size_t)index] != CNOR_PHYSICAL_ALLOCATED)
    {
        return CNOR_FALSE;
    }
    state->pages[(cnor_size_t)index] = CNOR_PHYSICAL_FREE;
    return CNOR_TRUE;
}

cnor_uint32_t
cnor_physical_page_size(const cnor_physical_t *state)
{
    return state && state->page_shift < 32u ? ((cnor_uint32_t)1u) << state->page_shift : 0;
}
