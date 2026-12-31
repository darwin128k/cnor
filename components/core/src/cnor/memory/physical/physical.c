/**
 * @file
 * @brief First-fit allocation from caller-supplied physical page state.
 */
#include "cnor/memory/physical.h"
#include "cnor/memory/map.h"
#include "lh/math/pow2.h"
#include "lh/math/range.h"
#include "lh/math/align.h"
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief Determine if a complete page is inside usable RAM.
 * @param[in] config Valid allocator configuration.
 * @param[in] base Inclusive page base.
 * @param[in] end Exclusive page end.
 * @return true if one available map range covers the entire page.
 */
static lh_bool_t
available(const cnor_physical_config_t *config, lh_uint64_t base, lh_uint64_t end)
{
    for (lh_size_t i = 0; i < config->map_count; ++i)
    {
        const cnor_memory_range_t *range = &config->map[i];
        if (range->base > base)
        {
            break;
        }
        if (range->kind == CNOR_MEMORY_AVAILABLE && range->base <= base &&
            end <= range->base + range->size)
        {
            return LH_TRUE;
        }
    }
    return LH_FALSE;
}

/**
 * @brief Determine if any reservation overlaps a physical page.
 * @param[in] config Valid allocator configuration.
 * @param[in] base Inclusive page base.
 * @param[in] end Exclusive page end.
 * @return true if any byte is reserved.
 */
static lh_bool_t
excluded(const cnor_physical_config_t *config, lh_uint64_t base, lh_uint64_t end)
{
    for (lh_size_t i = 0; i < config->reserved_count; ++i)
    {
        const cnor_memory_span_t *span = &config->reserved[i];
        if (base < span->base + span->size && span->base < end)
        {
            return LH_TRUE;
        }
    }
    return LH_FALSE;
}

lh_bool_t
cnor_physical_init(cnor_physical_t *state, cnor_physical_page_t *pages, lh_size_t capacity,
                   const cnor_physical_config_t *config)
{
    lh_uint32_t shift;
    if (!state || !pages || !config || !lh_math_pow2_shift_u32(config->page_size, &shift) ||
        !config->arena.size ||
        !lh_math_range_u64(LH_UINT64_MAX, config->arena.base, config->arena.size) ||
        !lh_math_align_is_u64(config->arena.base, config->page_size) ||
        !lh_math_align_is_u64(config->arena.size, config->page_size) ||
        (config->reserved_count && !config->reserved) ||
        !cnor_memory_map_validate(config->map, config->map_count))
    {
        return LH_FALSE;
    }

    lh_uint64_t count = config->arena.size >> shift;
    if (count > capacity)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < config->reserved_count; ++i)
    {
        const cnor_memory_span_t *span = &config->reserved[i];
        if (!span->size || !lh_math_range_u64(LH_UINT64_MAX, span->base, span->size))
        {
            return LH_FALSE;
        }
    }

    for (lh_size_t i = 0; i < (lh_size_t)count; ++i)
    {
        lh_uint64_t base = config->arena.base + ((lh_uint64_t)i << shift);
        lh_uint64_t end = base + config->page_size;
        pages[i] = available(config, base, end) && !excluded(config, base, end)
                       ? CNOR_PHYSICAL_FREE
                       : CNOR_PHYSICAL_UNAVAILABLE;
    }
    state->arena = config->arena;
    state->page_shift = shift;
    state->pages = pages;
    state->page_count = (lh_size_t)count;
    return LH_TRUE;
}

lh_bool_t
cnor_physical_allocate(cnor_physical_t *state, lh_uint64_t *address)
{
    if (!state || !address)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < state->page_count; ++i)
    {
        if (state->pages[i] == CNOR_PHYSICAL_FREE)
        {
            state->pages[i] = CNOR_PHYSICAL_ALLOCATED;
            *address = state->arena.base + ((lh_uint64_t)i << state->page_shift);
            return LH_TRUE;
        }
    }
    return LH_FALSE;
}

lh_bool_t
cnor_physical_release(cnor_physical_t *state, lh_uint64_t address)
{
    if (!state || address < state->arena.base)
    {
        return LH_FALSE;
    }
    lh_uint64_t offset = address - state->arena.base;
    lh_uint64_t index = offset >> state->page_shift;
    if (offset >= state->arena.size || (index << state->page_shift) != offset ||
        state->pages[(lh_size_t)index] != CNOR_PHYSICAL_ALLOCATED)
    {
        return LH_FALSE;
    }
    state->pages[(lh_size_t)index] = CNOR_PHYSICAL_FREE;
    return LH_TRUE;
}

lh_uint32_t
cnor_physical_page_size(const cnor_physical_t *state)
{
    return state && state->page_shift < 32u ? ((lh_uint32_t)1u) << state->page_shift : 0;
}
