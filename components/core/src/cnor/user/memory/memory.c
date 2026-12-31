/**
 * @file
 * @brief Preflight each caller-owned user page before copying user bytes.
 */
#include "cnor/user/memory.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_user_memory_validate(const cnor_process_pages_t *pages, cnor_uint32_t address,
                          cnor_size_t size, cnor_bool_t writable)
{
    if (!pages || !pages->page_bytes || !size || size - 1u > CNOR_UINT32_MAX - address)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t cursor = address;
    cnor_uint64_t end = cursor + size - 1u;
    for (;;)
    {
        cnor_virtual_mapping_t mapping;
        if (!cnor_process_pages_owns(pages, cursor) ||
            (writable && (!cnor_virtual_lookup(pages->space, cursor, &mapping) || !mapping.user ||
                          !mapping.writable)))
        {
            return CNOR_FALSE;
        }
        cnor_uint64_t next =
            (cursor & ~((cnor_uint64_t)pages->page_bytes - 1u)) + pages->page_bytes;
        if (next > end)
        {
            break;
        }
        cursor = next;
    }
    return CNOR_TRUE;
}

cnor_bool_t
cnor_user_memory_read(const cnor_process_pages_t *pages, cnor_user_read_fn_t read, void *context,
                      cnor_uint32_t address, cnor_uint8_t *destination, cnor_size_t size)
{
    return read && destination && cnor_user_memory_validate(pages, address, size, CNOR_FALSE) &&
           read(context, address, destination, size);
}

cnor_bool_t
cnor_user_memory_write(const cnor_process_pages_t *pages, cnor_user_write_fn_t write, void *context,
                       cnor_uint32_t address, const cnor_uint8_t *source, cnor_size_t size)
{
    return write && source && cnor_user_memory_validate(pages, address, size, CNOR_TRUE) &&
           write(context, address, source, size);
}
