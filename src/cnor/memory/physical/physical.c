/**
 * @file
 * @brief First-fit allocation from caller-supplied physical page state.
 */
#include "cnor/memory/physical.h"
#include "cnor/memory/map.h"

/**
 * @brief Determine if a complete page is inside usable RAM.
 * @param[in] config Valid allocator configuration.
 * @param[in] base Inclusive page base.
 * @param[in] end Exclusive page end.
 * @return true if one available map range covers the entire page.
 */
static bool
available(const cnor_physical_config_t *config, uint64_t base, uint64_t end)
{
    for (size_t i = 0; i < config->map_count; ++i)
    {
        const cnor_memory_range_t *range = &config->map[i];
        if (range->base > base)
        {
            break;
        }
        if (range->kind == CNOR_MEMORY_AVAILABLE && range->base <= base &&
            end <= range->base + range->size)
        {
            return true;
        }
    }
    return false;
}

/**
 * @brief Determine if any reservation overlaps a physical page.
 * @param[in] config Valid allocator configuration.
 * @param[in] base Inclusive page base.
 * @param[in] end Exclusive page end.
 * @return true if any byte is reserved.
 */
static bool
excluded(const cnor_physical_config_t *config, uint64_t base, uint64_t end)
{
    for (size_t i = 0; i < config->reserved_count; ++i)
    {
        const cnor_memory_span_t *span = &config->reserved[i];
        if (base < span->base + span->size && span->base < end)
        {
            return true;
        }
    }
    return false;
}

bool
cnor_physical_init(cnor_physical_t *state, cnor_physical_page_t *pages, size_t capacity,
                   const cnor_physical_config_t *config)
{
    if (!state || !pages || !config || !config->page_size ||
        (config->page_size & (config->page_size - 1u)) || !config->arena.size ||
        config->arena.size > UINT64_MAX - config->arena.base ||
        (config->arena.base & (config->page_size - 1u)) ||
        (config->arena.size & (config->page_size - 1u)) ||
        (config->reserved_count && !config->reserved) ||
        !cnor_memory_map_validate(config->map, config->map_count))
    {
        return false;
    }

    unsigned shift = 0;
    for (uint32_t size = config->page_size; size > 1u; size >>= 1u)
    {
        ++shift;
    }
    uint64_t count = config->arena.size >> shift;
    if (count > capacity)
    {
        return false;
    }
    for (size_t i = 0; i < config->reserved_count; ++i)
    {
        const cnor_memory_span_t *span = &config->reserved[i];
        if (!span->size || span->size > UINT64_MAX - span->base)
        {
            return false;
        }
    }

    for (size_t i = 0; i < (size_t)count; ++i)
    {
        uint64_t base = config->arena.base + ((uint64_t)i << shift);
        uint64_t end = base + config->page_size;
        pages[i] = available(config, base, end) && !excluded(config, base, end)
                       ? CNOR_PHYSICAL_FREE
                       : CNOR_PHYSICAL_UNAVAILABLE;
    }
    state->arena = config->arena;
    state->page_shift = shift;
    state->pages = pages;
    state->page_count = (size_t)count;
    return true;
}

bool
cnor_physical_allocate(cnor_physical_t *state, uint64_t *address)
{
    if (!state || !address)
    {
        return false;
    }
    for (size_t i = 0; i < state->page_count; ++i)
    {
        if (state->pages[i] == CNOR_PHYSICAL_FREE)
        {
            state->pages[i] = CNOR_PHYSICAL_ALLOCATED;
            *address = state->arena.base + ((uint64_t)i << state->page_shift);
            return true;
        }
    }
    return false;
}

bool
cnor_physical_release(cnor_physical_t *state, uint64_t address)
{
    if (!state || address < state->arena.base)
    {
        return false;
    }
    uint64_t offset = address - state->arena.base;
    uint64_t index = offset >> state->page_shift;
    if (offset >= state->arena.size || (index << state->page_shift) != offset ||
        state->pages[(size_t)index] != CNOR_PHYSICAL_ALLOCATED)
    {
        return false;
    }
    state->pages[(size_t)index] = CNOR_PHYSICAL_FREE;
    return true;
}

uint32_t
cnor_physical_page_size(const cnor_physical_t *state)
{
    return state && state->page_shift < 32u ? UINT32_C(1) << state->page_shift : 0;
}
