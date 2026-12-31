/**
 * @file
 * @brief Preflight each caller-owned user page before copying user bytes.
 */
#include "cnor/user/memory.h"
#include "lh/core/util/addr.h"
#include "lh/core/bit/ops.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_user_memory_validate(const cnor_process_pages_t *pages, lh_u32_t address, lh_usize_t size,
                          lh_bool_t writable)
{
    if (!pages || !pages->page_bytes || !size || size - 1u > LH_U32_T_MAX - address)
    {
        return lh_bool_false;
    }
    lh_u64_t cursor = address;
    lh_u64_t end = cursor + size - 1u;
    for (;;)
    {
        cnor_virtual_mapping_t mapping;
        if (!cnor_process_pages_owns(pages, cursor) ||
            (writable && (!cnor_virtual_lookup(pages->space, cursor, &mapping) || !mapping.user ||
                          !mapping.writable)))
        {
            return lh_bool_false;
        }
        lh_u64_t next = lh_addr_align_down(cursor, (lh_u64_t)pages->page_bytes) + pages->page_bytes;
        if (next > end)
        {
            break;
        }
        cursor = next;
    }
    return lh_bool_true;
}

lh_bool_t
cnor_user_memory_read(const cnor_process_pages_t *pages, cnor_user_read_fn_t read, void *context,
                      lh_u32_t address, lh_u8_t *destination, lh_usize_t size)
{
    return read && destination && cnor_user_memory_validate(pages, address, size, lh_bool_false) &&
           read(context, address, destination, size);
}

lh_bool_t
cnor_user_memory_write(const cnor_process_pages_t *pages, cnor_user_write_fn_t write, void *context,
                       lh_u32_t address, const lh_u8_t *source, lh_usize_t size)
{
    return write && source && cnor_user_memory_validate(pages, address, size, lh_bool_true) &&
           write(context, address, source, size);
}
