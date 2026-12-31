/**
 * @file
 * @brief Preflight each caller-owned user page before copying user bytes.
 */
#include "cnor/user/memory.h"
#include "lh/math/align.h"
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_user_memory_validate(const cnor_process_pages_t *pages, lh_uint32_t address, lh_size_t size,
                          lh_bool_t writable)
{
    if (!pages || !pages->page_bytes || !size || size - 1u > LH_UINT32_MAX - address)
    {
        return LH_FALSE;
    }
    lh_uint64_t cursor = address;
    lh_uint64_t end = cursor + size - 1u;
    for (;;)
    {
        cnor_virtual_mapping_t mapping;
        if (!cnor_process_pages_owns(pages, cursor) ||
            (writable && (!cnor_virtual_lookup(pages->space, cursor, &mapping) || !mapping.user ||
                          !mapping.writable)))
        {
            return LH_FALSE;
        }
        lh_uint64_t next = lh_math_align_down_u64(cursor, pages->page_bytes) + pages->page_bytes;
        if (next > end)
        {
            break;
        }
        cursor = next;
    }
    return LH_TRUE;
}

lh_bool_t
cnor_user_memory_read(const cnor_process_pages_t *pages, cnor_user_read_fn_t read, void *context,
                      lh_uint32_t address, lh_uint8_t *destination, lh_size_t size)
{
    return read && destination && cnor_user_memory_validate(pages, address, size, LH_FALSE) &&
           read(context, address, destination, size);
}

lh_bool_t
cnor_user_memory_write(const cnor_process_pages_t *pages, cnor_user_write_fn_t write, void *context,
                       lh_uint32_t address, const lh_uint8_t *source, lh_size_t size)
{
    return write && source && cnor_user_memory_validate(pages, address, size, LH_TRUE) &&
           write(context, address, source, size);
}
