/**
 * @file
 * @brief Translate portable single-page operations to ARM926 paging entries.
 */
#include "adapters/hardware/arm/paging/paging.h"
#include "adapters/hardware/arm/paging/layout.h"
#include "adapters/hardware/arm/paging/register.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Locate the table for an address, if the directory entry is present.
 * @param[in] state Initialized native address space.
 * @param[in] address Supported 32-bit virtual address.
 * @return Identity pointer to the table or NULL.
 */
static volatile cnor_uint32_t *
table_at(const cnor_arm_paging_t *state, cnor_uint32_t address)
{
    cnor_uint32_t entry = state->directory[address >> CNOR_ARM_DIRECTORY_SHIFT];
    if ((entry & CNOR_ARM_DESCRIPTOR_MASK) != CNOR_ARM_COARSE_DESCRIPTOR)
    {
        return CNOR_NULL;
    }
    return (volatile cnor_uint32_t *)(cnor_uintptr_t)(entry & CNOR_ARM_COARSE_MASK);
}

/**
 * @brief Compute the index of a page entry within its table.
 * @param[in] address Supported 32-bit virtual address.
 * @return Entry index in the range from zero to the final entry.
 */
static cnor_size_t
page_index(cnor_uint32_t address)
{
    return (address >> CNOR_ARM_TABLE_SHIFT) & (CNOR_ARM_TABLE_ENTRIES - 1u);
}

/**
 * @brief Install a page mapping without replacing an existing entry.
 * @param[in,out] context Initialized native address space.
 * @param[in] virtual_base Aligned virtual base.
 * @param[in] physical_base Aligned physical base.
 * @param[in] writable Whether writes are permitted.
 * @param[in] user Whether user-mode reads are permitted.
 * @return true on success, false for unsupported addresses, duplicate or exhausted table pool.
 */
static cnor_bool_t
map_page(void *context, cnor_uint64_t virtual_base, cnor_uint64_t physical_base,
         cnor_bool_t writable, cnor_bool_t user)
{
    cnor_arm_paging_t *state = context;
    if (virtual_base > CNOR_UINT32_MAX || physical_base > CNOR_UINT32_MAX)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t address = (cnor_uint32_t)virtual_base;
    volatile cnor_uint32_t *table = table_at(state, address);
    if (!table)
    {
        if (state->used == state->capacity)
        {
            return CNOR_FALSE;
        }
        table = state->tables + state->used * CNOR_ARM_TABLE_ENTRIES;
        for (cnor_size_t i = 0; i < CNOR_ARM_TABLE_ENTRIES; ++i)
        {
            table[i] = 0;
        }
        state->directory[address >> CNOR_ARM_DIRECTORY_SHIFT] =
            (cnor_uint32_t)(cnor_uintptr_t)table | CNOR_ARM_COARSE_DESCRIPTOR |
            CNOR_ARM_COARSE_REQUIRED;
        ++state->used;
    }
    cnor_size_t index = page_index(address);
    if ((table[index] & CNOR_ARM_DESCRIPTOR_MASK) == CNOR_ARM_SMALL_DESCRIPTOR)
    {
        return CNOR_FALSE;
    }
    table[index] = (cnor_uint32_t)physical_base | CNOR_ARM_SMALL_DESCRIPTOR |
                   (user ? CNOR_ARM_PAGE_USER : 0u) | (writable ? CNOR_ARM_PAGE_WRITABLE : 0u);
    if (state->active)
    {
        cnor_arm_paging_invalidate();
    }
    return CNOR_TRUE;
}

/**
 * @brief Remove a present page and invalidate its active translation.
 * @param[in,out] context Initialized native address space.
 * @param[in] virtual_base Aligned virtual base.
 * @return true if removed, false if unsupported or absent.
 */
static cnor_bool_t
unmap_page(void *context, cnor_uint64_t virtual_base)
{
    cnor_arm_paging_t *state = context;
    if (virtual_base > CNOR_UINT32_MAX)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t address = (cnor_uint32_t)virtual_base;
    volatile cnor_uint32_t *table = table_at(state, address);
    cnor_size_t index = page_index(address);
    if (!table || (table[index] & CNOR_ARM_DESCRIPTOR_MASK) != CNOR_ARM_SMALL_DESCRIPTOR)
    {
        return CNOR_FALSE;
    }
    table[index] = 0;
    if (state->active)
    {
        cnor_arm_paging_invalidate();
    }
    return CNOR_TRUE;
}

/**
 * @brief Read the present frame and write permission for a virtual page.
 * @param[in] context Initialized native address space.
 * @param[in] virtual_base Aligned virtual base.
 * @param[out] mapping Writable decoded entry.
 * @return true if present, false if unsupported or absent.
 */
static cnor_bool_t
lookup_page(void *context, cnor_uint64_t virtual_base, cnor_virtual_mapping_t *mapping)
{
    const cnor_arm_paging_t *state = context;
    if (virtual_base > CNOR_UINT32_MAX)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t address = (cnor_uint32_t)virtual_base;
    volatile cnor_uint32_t *table = table_at(state, address);
    if (!table)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t entry = table[page_index(address)];
    if ((entry & CNOR_ARM_DESCRIPTOR_MASK) != CNOR_ARM_SMALL_DESCRIPTOR)
    {
        return CNOR_FALSE;
    }
    mapping->physical = entry & CNOR_ARM_FRAME_MASK;
    mapping->writable = (entry & CNOR_ARM_PAGE_WRITABLE) == CNOR_ARM_PAGE_WRITABLE;
    mapping->user = (entry & CNOR_ARM_PAGE_USER) == CNOR_ARM_PAGE_USER;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_arm_paging_init(cnor_arm_paging_t *state, cnor_virtual_backend_t *backend,
                     volatile cnor_uint32_t *directory, volatile cnor_uint32_t *tables,
                     cnor_size_t capacity)
{
    cnor_uint64_t directory_base = (cnor_uintptr_t)directory;
    cnor_uint64_t tables_base = (cnor_uintptr_t)tables;
    if (!state || !backend || !directory || !tables || !capacity ||
        capacity > CNOR_ARM_DIRECTORY_ENTRIES ||
        (directory_base & (CNOR_ARM_DIRECTORY_BYTES - 1u)) ||
        (tables_base & (CNOR_ARM_TABLE_BYTES - 1u)) || directory_base > CNOR_UINT32_MAX ||
        tables_base > CNOR_UINT32_MAX)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t directory_end = directory_base + CNOR_ARM_DIRECTORY_BYTES;
    cnor_uint64_t tables_end = tables_base + (cnor_uint64_t)capacity * CNOR_ARM_TABLE_BYTES;
    if (directory_end - 1u > CNOR_UINT32_MAX || tables_end - 1u > CNOR_UINT32_MAX ||
        (directory_base < tables_end && tables_base < directory_end))
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < CNOR_ARM_DIRECTORY_ENTRIES; ++i)
    {
        directory[i] = 0;
    }
    state->directory = directory;
    state->tables = tables;
    state->capacity = capacity;
    state->used = 0;
    state->active = CNOR_FALSE;
    backend->map = map_page;
    backend->unmap = unmap_page;
    backend->lookup = lookup_page;
    backend->context = state;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_arm_paging_activate(cnor_arm_paging_t *state)
{
    if (!state || state->active)
    {
        return CNOR_FALSE;
    }
    if (!cnor_arm_paging_enable_register((cnor_uint32_t)(cnor_uintptr_t)state->directory))
    {
        return CNOR_FALSE;
    }
    state->active = CNOR_TRUE;
    return CNOR_TRUE;
}

void
cnor_arm_paging_deactivate(cnor_arm_paging_t *state)
{
    if (state && state->active)
    {
        cnor_arm_paging_disable_register();
        state->active = CNOR_FALSE;
    }
}

cnor_bool_t
cnor_arm_paging_select(void *previous, void *next)
{
    cnor_arm_paging_t *old = previous;
    cnor_arm_paging_t *new_space = next;
    if ((old && !old->active) || (new_space && new_space->active))
    {
        return CNOR_FALSE;
    }
    if (!new_space)
    {
        cnor_arm_paging_deactivate(old);
        return CNOR_TRUE;
    }
    if (!old)
    {
        return cnor_arm_paging_activate(new_space);
    }
    cnor_arm_paging_switch_register((cnor_uint32_t)(cnor_uintptr_t)new_space->directory);
    old->active = CNOR_FALSE;
    new_space->active = CNOR_TRUE;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_arm_paging_protect_identity(cnor_arm_paging_t *state, cnor_uint32_t address,
                                 cnor_bool_t writable)
{
    if (!state || !state->active || (address & (CNOR_ARM_PAGE_SIZE - 1u)))
    {
        return CNOR_FALSE;
    }
    volatile cnor_uint32_t *table = table_at(state, address);
    if (!table)
    {
        return CNOR_FALSE;
    }
    cnor_size_t index = page_index(address);
    cnor_uint32_t entry = table[index];
    if ((entry & CNOR_ARM_DESCRIPTOR_MASK) != CNOR_ARM_SMALL_DESCRIPTOR ||
        (entry & CNOR_ARM_FRAME_MASK) != address || (entry & CNOR_ARM_PAGE_USER))
    {
        return CNOR_FALSE;
    }
    table[index] = (entry & ~CNOR_ARM_PAGE_WRITABLE) | (writable ? CNOR_ARM_PAGE_WRITABLE : 0u);
    cnor_arm_paging_invalidate();
    return CNOR_TRUE;
}
