/**
 * @file
 * @brief Validate portable virtual memory operations and delegate table mechanics.
 */
#include "cnor/memory/virtual.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_virtual_init(cnor_virtual_t *space, cnor_uint32_t page_size,
                  const cnor_virtual_backend_t *backend)
{
    if (!space || !page_size || (page_size & (page_size - 1u)) || !backend || !backend->map ||
        !backend->unmap || !backend->lookup)
    {
        return CNOR_FALSE;
    }
    space->page_size = page_size;
    space->backend = backend;
    return CNOR_TRUE;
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
static cnor_bool_t
map_access(cnor_virtual_t *space, cnor_uint64_t virtual_base, cnor_uint64_t physical_base,
           cnor_bool_t writable, cnor_bool_t user)
{
    if (!space || (virtual_base & (space->page_size - 1u)) ||
        (physical_base & (space->page_size - 1u)))
    {
        return CNOR_FALSE;
    }
    return space->backend->map(space->backend->context, virtual_base, physical_base, writable,
                               user);
}

cnor_bool_t
cnor_virtual_map(cnor_virtual_t *space, cnor_uint64_t virtual_base, cnor_uint64_t physical_base,
                 cnor_bool_t writable)
{
    return map_access(space, virtual_base, physical_base, writable, CNOR_FALSE);
}

cnor_bool_t
cnor_virtual_map_user(cnor_virtual_t *space, cnor_uint64_t virtual_base,
                      cnor_uint64_t physical_base, cnor_bool_t writable)
{
    return map_access(space, virtual_base, physical_base, writable, CNOR_TRUE);
}

cnor_bool_t
cnor_virtual_unmap(cnor_virtual_t *space, cnor_uint64_t virtual_base)
{
    if (!space || (virtual_base & (space->page_size - 1u)))
    {
        return CNOR_FALSE;
    }
    return space->backend->unmap(space->backend->context, virtual_base);
}

cnor_bool_t
cnor_virtual_lookup(const cnor_virtual_t *space, cnor_uint64_t address,
                    cnor_virtual_mapping_t *mapping)
{
    if (!space || !mapping)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t offset = address & (space->page_size - 1u);
    cnor_virtual_mapping_t result;
    if (!space->backend->lookup(space->backend->context, address - offset, &result) ||
        (result.physical & (space->page_size - 1u)))
    {
        return CNOR_FALSE;
    }
    result.physical += offset;
    *mapping = result;
    return CNOR_TRUE;
}

cnor_uint32_t
cnor_virtual_page_size(const cnor_virtual_t *space)
{
    return space ? space->page_size : 0;
}
