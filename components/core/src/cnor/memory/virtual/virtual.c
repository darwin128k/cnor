/**
 * @file
 * @brief Validate portable virtual memory operations and delegate table mechanics.
 */
#include "lh/math/align.h"
#include "lh/math/pow2.h"
#include "cnor/memory/virtual.h"
#include "lh/numeric/fixed/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_virtual_init(cnor_virtual_t *space, lh_uint32_t page_size,
                  const cnor_virtual_backend_t *backend)
{
    if (!space || !lh_math_pow2_is_u32(page_size) || !backend || !backend->map || !backend->unmap ||
        !backend->lookup)
    {
        return LH_FALSE;
    }
    space->page_size = page_size;
    space->backend = backend;
    return LH_TRUE;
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
map_access(cnor_virtual_t *space, lh_uint64_t virtual_base, lh_uint64_t physical_base,
           lh_bool_t writable, lh_bool_t user)
{
    if (!space || !lh_math_align_is_u64(virtual_base, space->page_size) ||
        !lh_math_align_is_u64(physical_base, space->page_size))
    {
        return LH_FALSE;
    }
    return space->backend->map(space->backend->context, virtual_base, physical_base, writable,
                               user);
}

lh_bool_t
cnor_virtual_map(cnor_virtual_t *space, lh_uint64_t virtual_base, lh_uint64_t physical_base,
                 lh_bool_t writable)
{
    return map_access(space, virtual_base, physical_base, writable, LH_FALSE);
}

lh_bool_t
cnor_virtual_map_user(cnor_virtual_t *space, lh_uint64_t virtual_base, lh_uint64_t physical_base,
                      lh_bool_t writable)
{
    return map_access(space, virtual_base, physical_base, writable, LH_TRUE);
}

lh_bool_t
cnor_virtual_unmap(cnor_virtual_t *space, lh_uint64_t virtual_base)
{
    if (!space || !lh_math_align_is_u64(virtual_base, space->page_size))
    {
        return LH_FALSE;
    }
    return space->backend->unmap(space->backend->context, virtual_base);
}

lh_bool_t
cnor_virtual_lookup(const cnor_virtual_t *space, lh_uint64_t address,
                    cnor_virtual_mapping_t *mapping)
{
    if (!space || !mapping)
    {
        return LH_FALSE;
    }
    lh_uint64_t offset = lh_math_align_offset_u64(address, space->page_size);
    cnor_virtual_mapping_t result;
    if (!space->backend->lookup(space->backend->context, address - offset, &result) ||
        !lh_math_align_is_u64(result.physical, space->page_size))
    {
        return LH_FALSE;
    }
    result.physical += offset;
    *mapping = result;
    return LH_TRUE;
}

lh_uint32_t
cnor_virtual_page_size(const cnor_virtual_t *space)
{
    return space ? space->page_size : 0;
}
