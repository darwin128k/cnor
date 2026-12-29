/**
 * @file
 * @brief Track allocated frames before any fallible initialization or mapping.
 */
#include "cnor/process/pages.h"

bool
cnor_process_pages_init(cnor_process_pages_t *pages, cnor_physical_t *physical,
                        cnor_virtual_t *space, cnor_process_page_t *slots, size_t capacity,
                        cnor_process_fill_fn_t fill, void *context)
{
    uint32_t size = cnor_physical_page_size(physical);
    if (!pages || !size || size != cnor_virtual_page_size(space) || !slots || !capacity || !fill ||
        (uint32_t)(size_t)size != size)
    {
        return false;
    }
    pages->physical = physical;
    pages->space = space;
    pages->slots = slots;
    pages->capacity = capacity;
    pages->count = 0;
    pages->page_bytes = size;
    pages->fill = fill;
    pages->context = context;
    return true;
}

bool
cnor_process_pages_add(cnor_process_pages_t *pages, uint64_t address, bool writable, size_t offset,
                       const uint8_t *source, size_t count)
{
    cnor_virtual_mapping_t old;
    if (!pages || pages->count == pages->capacity || !pages->page_bytes ||
        (address & (pages->page_bytes - 1u)) || offset > pages->page_bytes ||
        count > pages->page_bytes - offset || (count && !source) ||
        cnor_virtual_lookup(pages->space, address, &old))
    {
        return false;
    }
    for (size_t i = 0; i < pages->count; ++i)
    {
        if (pages->slots[i].address == address)
        {
            return false;
        }
    }
    uint64_t frame;
    if (!cnor_physical_allocate(pages->physical, &frame))
    {
        return false;
    }
    cnor_process_page_t *slot = &pages->slots[pages->count++];
    slot->address = address;
    slot->physical = frame;
    slot->mapped = false;
    if (!pages->fill(pages->context, frame, pages->page_bytes, offset, source, count) ||
        !cnor_virtual_map_user(pages->space, address, frame, writable))
    {
        return false;
    }
    slot->mapped = true;
    return true;
}

bool
cnor_process_pages_owns(const cnor_process_pages_t *pages, uint64_t address)
{
    if (!pages || !pages->page_bytes)
    {
        return false;
    }
    uint64_t base = address & ~((uint64_t)pages->page_bytes - 1u);
    for (size_t i = 0; i < pages->count; ++i)
    {
        const cnor_process_page_t *slot = &pages->slots[i];
        if (slot->mapped && slot->address == base)
        {
            cnor_virtual_mapping_t mapping;
            return cnor_virtual_lookup(pages->space, base, &mapping) && mapping.user &&
                   mapping.physical == slot->physical;
        }
    }
    return false;
}

bool
cnor_process_pages_release(cnor_process_pages_t *pages)
{
    if (!pages)
    {
        return false;
    }
    size_t retained = 0;
    for (size_t i = 0; i < pages->count; ++i)
    {
        cnor_process_page_t slot = pages->slots[i];
        if (slot.mapped && cnor_process_pages_owns(pages, slot.address) &&
            cnor_virtual_unmap(pages->space, slot.address))
        {
            slot.mapped = false;
        }
        if (slot.mapped || !cnor_physical_release(pages->physical, slot.physical))
        {
            pages->slots[retained++] = slot;
        }
    }
    pages->count = retained;
    return retained == 0;
}
