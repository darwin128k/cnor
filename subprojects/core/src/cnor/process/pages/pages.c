/**
 * @file
 * @brief Track allocated frames before any fallible initialization or mapping.
 */
#include "cnor/process/pages.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_process_pages_init(cnor_process_pages_t *pages, cnor_physical_t *physical,
                        cnor_virtual_t *space, cnor_process_page_t *slots, cnor_size_t capacity,
                        cnor_process_fill_fn_t fill, void *context)
{
    cnor_uint32_t size = cnor_physical_page_size(physical);
    if (!pages || !size || size != cnor_virtual_page_size(space) || !slots || !capacity || !fill ||
        (cnor_uint32_t)(cnor_size_t)size != size)
    {
        return CNOR_FALSE;
    }
    pages->physical = physical;
    pages->space = space;
    pages->slots = slots;
    pages->capacity = capacity;
    pages->count = 0;
    pages->page_bytes = size;
    pages->fill = fill;
    pages->context = context;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_process_pages_add(cnor_process_pages_t *pages, cnor_uint64_t address, cnor_bool_t writable,
                       cnor_size_t offset, const cnor_uint8_t *source, cnor_size_t count)
{
    cnor_virtual_mapping_t old;
    if (!pages || pages->count == pages->capacity || !pages->page_bytes ||
        (address & (pages->page_bytes - 1u)) || offset > pages->page_bytes ||
        count > pages->page_bytes - offset || (count && !source) ||
        cnor_virtual_lookup(pages->space, address, &old))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < pages->count; ++i)
    {
        if (pages->slots[i].address == address)
        {
            return CNOR_FALSE;
        }
    }
    cnor_uint64_t frame;
    if (!cnor_physical_allocate(pages->physical, &frame))
    {
        return CNOR_FALSE;
    }
    cnor_process_page_t *slot = &pages->slots[pages->count++];
    slot->address = address;
    slot->physical = frame;
    slot->mapped = CNOR_FALSE;
    if (!pages->fill(pages->context, frame, pages->page_bytes, offset, source, count) ||
        !cnor_virtual_map_user(pages->space, address, frame, writable))
    {
        return CNOR_FALSE;
    }
    slot->mapped = CNOR_TRUE;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_process_pages_owns(const cnor_process_pages_t *pages, cnor_uint64_t address)
{
    if (!pages || !pages->page_bytes)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t base = address & ~((cnor_uint64_t)pages->page_bytes - 1u);
    for (cnor_size_t i = 0; i < pages->count; ++i)
    {
        const cnor_process_page_t *slot = &pages->slots[i];
        if (slot->mapped && slot->address == base)
        {
            cnor_virtual_mapping_t mapping;
            return cnor_virtual_lookup(pages->space, base, &mapping) && mapping.user &&
                   mapping.physical == slot->physical;
        }
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_process_pages_release(cnor_process_pages_t *pages)
{
    if (!pages)
    {
        return CNOR_FALSE;
    }
    cnor_size_t retained = 0;
    for (cnor_size_t i = 0; i < pages->count; ++i)
    {
        cnor_process_page_t slot = pages->slots[i];
        if (slot.mapped && cnor_process_pages_owns(pages, slot.address) &&
            cnor_virtual_unmap(pages->space, slot.address))
        {
            slot.mapped = CNOR_FALSE;
        }
        if (slot.mapped || !cnor_physical_release(pages->physical, slot.physical))
        {
            pages->slots[retained++] = slot;
        }
    }
    pages->count = retained;
    return retained == 0;
}
