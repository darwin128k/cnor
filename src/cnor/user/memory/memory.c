/**
 * @file
 * @brief Preflight each caller-owned user page before copying user bytes.
 */
#include "cnor/user/memory.h"

bool
cnor_user_memory_validate(const cnor_process_pages_t *pages, uint32_t address, size_t size,
                          bool writable)
{
    if (!pages || !pages->page_bytes || !size || size - 1u > UINT32_MAX - address)
    {
        return false;
    }
    uint64_t cursor = address;
    uint64_t end = cursor + size - 1u;
    for (;;)
    {
        cnor_virtual_mapping_t mapping;
        if (!cnor_process_pages_owns(pages, cursor) ||
            (writable && (!cnor_virtual_lookup(pages->space, cursor, &mapping) || !mapping.user ||
                          !mapping.writable)))
        {
            return false;
        }
        uint64_t next = (cursor & ~((uint64_t)pages->page_bytes - 1u)) + pages->page_bytes;
        if (next > end)
        {
            break;
        }
        cursor = next;
    }
    return true;
}

bool
cnor_user_memory_read(const cnor_process_pages_t *pages, cnor_user_read_fn_t read, void *context,
                      uint32_t address, uint8_t *destination, size_t size)
{
    return read && destination && cnor_user_memory_validate(pages, address, size, false) &&
           read(context, address, destination, size);
}

bool
cnor_user_memory_write(const cnor_process_pages_t *pages, cnor_user_write_fn_t write, void *context,
                       uint32_t address, const uint8_t *source, size_t size)
{
    return write && source && cnor_user_memory_validate(pages, address, size, true) &&
           write(context, address, source, size);
}
