/**
 * @file
 * @brief Validate portable virtual memory operations and delegate table mechanics.
 */
#include "lh/core/util/addr.h"
#include "lh/core/bit/ops.h"
#include "lh/core/math/ops.h"
#include "cnor/memory/virtual.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_virtual_init(cnor_virtual_t *space, lh_u32_t page_size, const cnor_virtual_backend_t *backend)
{
    if (!space || !lh_math_is_power_of_two(page_size) || !backend || !backend->map ||
        !backend->unmap || !backend->lookup)
    {
        return lh_bool_false;
    }
    space->page_size = page_size;
    space->backend = backend;
    return lh_bool_true;
}

/**
 * @brief Validate page alignment and install a mapping through its backend.
 * @param[in,out] space Initialized address space.
 * @param[in] virtual_base Aligned requested virtual base.
 * @param[in] physical_base Aligned requested physical base.
 * @param[in] writable Whether writes are permitted.
 * @param[in] user Whether user access is allowed.
 * @return true on success, false for invalid or rejected mappings.
 */
static lh_bool_t
map_access(cnor_virtual_t *space, lh_u64_t virtual_base, lh_u64_t physical_base, lh_bool_t writable,
           lh_bool_t user)
{
    if (!space || !lh_addr_is_aligned(virtual_base, space->page_size) ||
        !lh_addr_is_aligned(physical_base, space->page_size))
    {
        return lh_bool_false;
    }
    return space->backend->map(space->backend->context, virtual_base, physical_base, writable,
                               user);
}

lh_bool_t
cnor_virtual_map(cnor_virtual_t *space, lh_u64_t virtual_base, lh_u64_t physical_base,
                 lh_bool_t writable)
{
    return map_access(space, virtual_base, physical_base, writable, lh_bool_false);
}

lh_bool_t
cnor_virtual_map_user(cnor_virtual_t *space, lh_u64_t virtual_base, lh_u64_t physical_base,
                      lh_bool_t writable)
{
    return map_access(space, virtual_base, physical_base, writable, lh_bool_true);
}

lh_bool_t
cnor_virtual_unmap(cnor_virtual_t *space, lh_u64_t virtual_base)
{
    if (!space || !lh_addr_is_aligned(virtual_base, space->page_size))
    {
        return lh_bool_false;
    }
    return space->backend->unmap(space->backend->context, virtual_base);
}

lh_bool_t
cnor_virtual_lookup(const cnor_virtual_t *space, lh_u64_t address, cnor_virtual_mapping_t *mapping)
{
    if (!space || !mapping)
    {
        return lh_bool_false;
    }
    lh_u64_t offset = lh_addr_align_by_offset(address, space->page_size);
    cnor_virtual_mapping_t result;
    if (!space->backend->lookup(space->backend->context, address - offset, &result) ||
        !lh_addr_is_aligned(result.physical, space->page_size))
    {
        return lh_bool_false;
    }
    result.physical += offset;
    *mapping = result;
    return lh_bool_true;
}

lh_u32_t
cnor_virtual_page_size(const cnor_virtual_t *space)
{
    return space ? space->page_size : 0;
}
