/**
 * @file
 * @brief Track allocated frames before any fallible initialization or mapping.
 */
#include "cnor/process/pages.h"
#include "lh/math/align.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_process_pages_init(cnor_process_pages_t *pages, cnor_physical_t *physical,
                        cnor_virtual_t *space, cnor_process_page_t *slots, lh_size_t capacity,
                        cnor_process_fill_fn_t fill, void *context)
{
    lh_uint32_t size = cnor_physical_page_size(physical);
    if (!pages || !size || size != cnor_virtual_page_size(space) || !slots || !capacity || !fill ||
        (lh_uint32_t)(lh_size_t)size != size)
    {
        return LH_FALSE;
    }
    pages->physical = physical;
    pages->space = space;
    pages->slots = slots;
    pages->capacity = capacity;
    pages->count = 0;
    pages->page_bytes = size;
    pages->fill = fill;
    pages->context = context;
    return LH_TRUE;
}

lh_bool_t
cnor_process_pages_add(cnor_process_pages_t *pages, lh_uint64_t address, lh_bool_t writable,
                       lh_size_t offset, const lh_uint8_t *source, lh_size_t count)
{
    cnor_virtual_mapping_t old;
    if (!pages || pages->count == pages->capacity || !pages->page_bytes ||
        !lh_math_align_is_u64(address, pages->page_bytes) || offset > pages->page_bytes ||
        count > pages->page_bytes - offset || (count && !source) ||
        cnor_virtual_lookup(pages->space, address, &old))
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < pages->count; ++i)
    {
        if (pages->slots[i].address == address)
        {
            return LH_FALSE;
        }
    }
    lh_uint64_t frame;
    if (!cnor_physical_allocate(pages->physical, &frame))
    {
        return LH_FALSE;
    }
    cnor_process_page_t *slot = &pages->slots[pages->count++];
    slot->address = address;
    slot->physical = frame;
    slot->mapped = LH_FALSE;
    if (!pages->fill(pages->context, frame, pages->page_bytes, offset, source, count) ||
        !cnor_virtual_map_user(pages->space, address, frame, writable))
    {
        return LH_FALSE;
    }
    slot->mapped = LH_TRUE;
    return LH_TRUE;
}

lh_bool_t
cnor_process_pages_owns(const cnor_process_pages_t *pages, lh_uint64_t address)
{
    if (!pages || !pages->page_bytes)
    {
        return LH_FALSE;
    }
    lh_uint64_t base = lh_math_align_down_u64(address, pages->page_bytes);
    for (lh_size_t i = 0; i < pages->count; ++i)
    {
        const cnor_process_page_t *slot = &pages->slots[i];
        if (slot->mapped && slot->address == base)
        {
            cnor_virtual_mapping_t mapping;
            return cnor_virtual_lookup(pages->space, base, &mapping) && mapping.user &&
                   mapping.physical == slot->physical;
        }
    }
    return LH_FALSE;
}

lh_bool_t
cnor_process_pages_release(cnor_process_pages_t *pages)
{
    if (!pages)
    {
        return LH_FALSE;
    }
    lh_size_t retained = 0;
    for (lh_size_t i = 0; i < pages->count; ++i)
    {
        cnor_process_page_t slot = pages->slots[i];
        if (slot.mapped && cnor_process_pages_owns(pages, slot.address) &&
            cnor_virtual_unmap(pages->space, slot.address))
        {
            slot.mapped = LH_FALSE;
        }
        if (slot.mapped || !cnor_physical_release(pages->physical, slot.physical))
        {
            pages->slots[retained++] = slot;
        }
    }
    pages->count = retained;
    return retained == 0;
}
