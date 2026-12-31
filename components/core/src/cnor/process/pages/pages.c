/**
 * @file
 * @brief Track allocated frames before any fallible initialization or mapping.
 */
#include "cnor/process/pages.h"
#include "lh/core/util/addr.h"
#include "lh/core/bit/ops.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_process_pages_init(cnor_process_pages_t *pages, cnor_physical_t *physical,
                        cnor_virtual_t *space, cnor_process_page_t *slots, lh_usize_t capacity,
                        cnor_process_fill_fn_t fill, void *context)
{
    lh_u32_t size = cnor_physical_page_size(physical);
    if (!pages || !size || size != cnor_virtual_page_size(space) || !slots || !capacity || !fill ||
        (lh_u32_t)(lh_usize_t)size != size)
    {
        return lh_bool_false;
    }
    pages->physical = physical;
    pages->space = space;
    pages->slots = slots;
    pages->capacity = capacity;
    pages->count = 0;
    pages->page_bytes = size;
    pages->fill = fill;
    pages->context = context;
    return lh_bool_true;
}

lh_bool_t
cnor_process_pages_add(cnor_process_pages_t *pages, lh_u64_t address, lh_bool_t writable,
                       lh_usize_t offset, const lh_u8_t *source, lh_usize_t count)
{
    cnor_virtual_mapping_t old;
    if (!pages || pages->count == pages->capacity || !pages->page_bytes ||
        !lh_addr_is_aligned(address, pages->page_bytes) || offset > pages->page_bytes ||
        count > pages->page_bytes - offset || (count && !source) ||
        cnor_virtual_lookup(pages->space, address, &old))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < pages->count; ++i)
    {
        if (pages->slots[i].address == address)
        {
            return lh_bool_false;
        }
    }
    lh_u64_t frame;
    if (!cnor_physical_allocate(pages->physical, &frame))
    {
        return lh_bool_false;
    }
    cnor_process_page_t *slot = &pages->slots[pages->count++];
    slot->address = address;
    slot->physical = frame;
    slot->mapped = lh_bool_false;
    if (!pages->fill(pages->context, frame, pages->page_bytes, offset, source, count) ||
        !cnor_virtual_map_user(pages->space, address, frame, writable))
    {
        return lh_bool_false;
    }
    slot->mapped = lh_bool_true;
    return lh_bool_true;
}

lh_bool_t
cnor_process_pages_owns(const cnor_process_pages_t *pages, lh_u64_t address)
{
    if (!pages || !pages->page_bytes)
    {
        return lh_bool_false;
    }
    lh_u64_t base = lh_addr_align_down(address, (lh_u64_t)pages->page_bytes);
    for (lh_usize_t i = 0; i < pages->count; ++i)
    {
        const cnor_process_page_t *slot = &pages->slots[i];
        if (slot->mapped && slot->address == base)
        {
            cnor_virtual_mapping_t mapping;
            return cnor_virtual_lookup(pages->space, base, &mapping) && mapping.user &&
                   mapping.physical == slot->physical;
        }
    }
    return lh_bool_false;
}

lh_bool_t
cnor_process_pages_release(cnor_process_pages_t *pages)
{
    if (!pages)
    {
        return lh_bool_false;
    }
    lh_usize_t retained = 0;
    for (lh_usize_t i = 0; i < pages->count; ++i)
    {
        cnor_process_page_t slot = pages->slots[i];
        if (slot.mapped && cnor_process_pages_owns(pages, slot.address) &&
            cnor_virtual_unmap(pages->space, slot.address))
        {
            slot.mapped = lh_bool_false;
        }
        if (slot.mapped || !cnor_physical_release(pages->physical, slot.physical))
        {
            pages->slots[retained++] = slot;
        }
    }
    pages->count = retained;
    return retained == 0;
}
