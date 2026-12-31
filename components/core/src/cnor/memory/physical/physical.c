/**
 * @file
 * @brief First-fit allocation from caller-supplied physical page state.
 */
#include "cnor/memory/physical.h"
#include "cnor/memory/map.h"
#include "lh/core/math/ops.h"
#include "lh/core/bit/scan.h"
#include "lh/core/util/interval.h"
#include "lh/core/util/addr.h"
#include "lh/core/bit/ops.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Determine if a complete page is inside usable RAM.
 * @param[in] config Valid allocator configuration.
 * @param[in] base Inclusive page base.
 * @param[in] end Exclusive page end.
 * @return true if one available map range covers the entire page.
 */
static lh_bool_t
available(const cnor_physical_config_t *config, lh_u64_t base, lh_u64_t end)
{
    for (lh_usize_t i = 0; i < config->map_count; ++i)
    {
        const cnor_memory_range_t *range = &config->map[i];
        if (range->base > base)
        {
            break;
        }
        if (range->kind == CNOR_MEMORY_AVAILABLE && range->base <= base &&
            end <= range->base + range->size)
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Determine if any reservation overlaps a physical page.
 * @param[in] config Valid allocator configuration.
 * @param[in] base Inclusive page base.
 * @param[in] end Exclusive page end.
 * @return true if any byte is reserved.
 */
static lh_bool_t
excluded(const cnor_physical_config_t *config, lh_u64_t base, lh_u64_t end)
{
    for (lh_usize_t i = 0; i < config->reserved_count; ++i)
    {
        const cnor_memory_span_t *span = &config->reserved[i];
        if (base < span->base + span->size && span->base < end)
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

lh_bool_t
cnor_physical_init(cnor_physical_t *state, cnor_physical_page_t *pages, lh_usize_t capacity,
                   const cnor_physical_config_t *config)
{
    if (!state || !pages || !config || !lh_math_is_power_of_two(config->page_size) ||
        !config->arena.size ||
        lh_interval_closed_is_add_overflow(config->arena.base, config->arena.size, 0u,
                                           LH_U64_T_MAX) ||
        !lh_addr_is_aligned(config->arena.base, config->page_size) ||
        !lh_addr_is_aligned(config->arena.size, config->page_size) ||
        (config->reserved_count && !config->reserved) ||
        !cnor_memory_map_validate(config->map, config->map_count))
    {
        return lh_bool_false;
    }

    lh_u32_t shift = (lh_u32_t)lh_bit_scan_forward_u32(config->page_size);
    lh_u64_t count = config->arena.size >> shift;
    if (count > capacity)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < config->reserved_count; ++i)
    {
        const cnor_memory_span_t *span = &config->reserved[i];
        if (!span->size ||
            lh_interval_closed_is_add_overflow(span->base, span->size, 0u, LH_U64_T_MAX))
        {
            return lh_bool_false;
        }
    }

    for (lh_usize_t i = 0; i < (lh_usize_t)count; ++i)
    {
        lh_u64_t base = config->arena.base + ((lh_u64_t)i << shift);
        lh_u64_t end = base + config->page_size;
        pages[i] = available(config, base, end) && !excluded(config, base, end)
                       ? CNOR_PHYSICAL_FREE
                       : CNOR_PHYSICAL_UNAVAILABLE;
    }
    state->arena = config->arena;
    state->page_shift = shift;
    state->pages = pages;
    state->page_count = (lh_usize_t)count;
    return lh_bool_true;
}

lh_bool_t
cnor_physical_allocate(cnor_physical_t *state, lh_u64_t *address)
{
    if (!state || !address)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < state->page_count; ++i)
    {
        if (state->pages[i] == CNOR_PHYSICAL_FREE)
        {
            state->pages[i] = CNOR_PHYSICAL_ALLOCATED;
            *address = state->arena.base + ((lh_u64_t)i << state->page_shift);
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

lh_bool_t
cnor_physical_release(cnor_physical_t *state, lh_u64_t address)
{
    if (!state || address < state->arena.base)
    {
        return lh_bool_false;
    }
    lh_u64_t offset = address - state->arena.base;
    lh_u64_t index = offset >> state->page_shift;
    if (offset >= state->arena.size || (index << state->page_shift) != offset ||
        state->pages[(lh_usize_t)index] != CNOR_PHYSICAL_ALLOCATED)
    {
        return lh_bool_false;
    }
    state->pages[(lh_usize_t)index] = CNOR_PHYSICAL_FREE;
    return lh_bool_true;
}

lh_u32_t
cnor_physical_page_size(const cnor_physical_t *state)
{
    return state && state->page_shift < 32u ? ((lh_u32_t)1u) << state->page_shift : 0;
}
