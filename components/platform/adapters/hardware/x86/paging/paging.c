/**
 * @file
 * @brief Translate portable single-page operations to legacy x86 paging entries.
 */
#include "adapters/hardware/x86/paging/paging.h"
#include "adapters/hardware/x86/paging/layout.h"
#include "adapters/hardware/x86/paging/register.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Locate the table for an address, if the directory entry is present.
 * @param[in] state Initialized native address space.
 * @param[in] address Supported 32-bit virtual address.
 * @return Identity pointer to the table or NULL.
 */
static volatile lh_u32_t *
table_at(const cnor_x86_paging_t *state, lh_u32_t address)
{
    lh_u32_t entry = state->directory[address >> CNOR_X86_DIRECTORY_SHIFT];
    if (!(entry & CNOR_X86_PAGE_PRESENT))
    {
        return lh_null;
    }
    return (volatile lh_u32_t *)(lh_uaddr_t)(entry & CNOR_X86_FRAME_MASK);
}

/**
 * @brief Compute the index of a page entry within its table.
 * @param[in] address Supported 32-bit virtual address.
 * @return Entry index in the range from zero to the final entry.
 */
static lh_usize_t
page_index(lh_u32_t address)
{
    return (address >> CNOR_X86_TABLE_SHIFT) & (CNOR_X86_PAGE_ENTRIES - 1u);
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
static lh_bool_t
map_page(void *context, lh_u64_t virtual_base, lh_u64_t physical_base, lh_bool_t writable,
         lh_bool_t user)
{
    cnor_x86_paging_t *state = context;
    if (virtual_base > LH_U32_T_MAX || physical_base > LH_U32_T_MAX)
    {
        return lh_bool_false;
    }
    lh_u32_t address = (lh_u32_t)virtual_base;
    volatile lh_u32_t *table = table_at(state, address);
    if (!table)
    {
        if (state->used == state->capacity)
        {
            return lh_bool_false;
        }
        table = state->tables + state->used * CNOR_X86_PAGE_ENTRIES;
        for (lh_usize_t i = 0; i < CNOR_X86_PAGE_ENTRIES; ++i)
        {
            table[i] = 0;
        }
        state->directory[address >> CNOR_X86_DIRECTORY_SHIFT] =
            (lh_u32_t)(lh_uaddr_t)table | CNOR_X86_PAGE_PRESENT | CNOR_X86_PAGE_WRITABLE |
            CNOR_X86_PAGE_USER;
        ++state->used;
    }
    lh_usize_t index = page_index(address);
    if (table[index] & CNOR_X86_PAGE_PRESENT)
    {
        return lh_bool_false;
    }
    table[index] = (lh_u32_t)physical_base | CNOR_X86_PAGE_PRESENT |
                   (writable ? CNOR_X86_PAGE_WRITABLE : 0u) | (user ? CNOR_X86_PAGE_USER : 0u);
    if (state->active)
    {
        cnor_x86_paging_invalidate(address);
    }
    return lh_bool_true;
}

/**
 * @brief Remove a present page and invalidate its active translation.
 * @param[in,out] context Initialized native address space.
 * @param[in] virtual_base Aligned virtual base.
 * @return true if removed, false if unsupported or absent.
 */
static lh_bool_t
unmap_page(void *context, lh_u64_t virtual_base)
{
    cnor_x86_paging_t *state = context;
    if (virtual_base > LH_U32_T_MAX)
    {
        return lh_bool_false;
    }
    lh_u32_t address = (lh_u32_t)virtual_base;
    volatile lh_u32_t *table = table_at(state, address);
    lh_usize_t index = page_index(address);
    if (!table || !(table[index] & CNOR_X86_PAGE_PRESENT))
    {
        return lh_bool_false;
    }
    table[index] = 0;
    if (state->active)
    {
        cnor_x86_paging_invalidate(address);
    }
    return lh_bool_true;
}

/**
 * @brief Read the present frame and write permission for a virtual page.
 * @param[in] context Initialized native address space.
 * @param[in] virtual_base Aligned virtual base.
 * @param[out] mapping Writable decoded entry.
 * @return true if present, false if unsupported or absent.
 */
static lh_bool_t
lookup_page(void *context, lh_u64_t virtual_base, cnor_virtual_mapping_t *mapping)
{
    const cnor_x86_paging_t *state = context;
    if (virtual_base > LH_U32_T_MAX)
    {
        return lh_bool_false;
    }
    lh_u32_t address = (lh_u32_t)virtual_base;
    volatile lh_u32_t *table = table_at(state, address);
    if (!table)
    {
        return lh_bool_false;
    }
    lh_u32_t entry = table[page_index(address)];
    if (!(entry & CNOR_X86_PAGE_PRESENT))
    {
        return lh_bool_false;
    }
    mapping->physical = entry & CNOR_X86_FRAME_MASK;
    mapping->writable = (entry & CNOR_X86_PAGE_WRITABLE) != 0;
    mapping->user = (entry & CNOR_X86_PAGE_USER) != 0;
    return lh_bool_true;
}

lh_bool_t
cnor_x86_paging_init(cnor_x86_paging_t *state, cnor_virtual_backend_t *backend,
                     volatile lh_u32_t *directory, volatile lh_u32_t *tables, lh_usize_t capacity)
{
    lh_u64_t directory_base = (lh_uaddr_t)directory;
    lh_u64_t tables_base = (lh_uaddr_t)tables;
    if (!state || !backend || !directory || !tables || !capacity ||
        capacity > CNOR_X86_PAGE_ENTRIES || (directory_base & (CNOR_X86_PAGE_SIZE - 1u)) ||
        (tables_base & (CNOR_X86_PAGE_SIZE - 1u)) || directory_base > LH_U32_T_MAX ||
        tables_base > LH_U32_T_MAX)
    {
        return lh_bool_false;
    }
    lh_u64_t directory_end = directory_base + CNOR_X86_PAGE_SIZE;
    lh_u64_t tables_end = tables_base + (lh_u64_t)capacity * CNOR_X86_PAGE_SIZE;
    if (directory_end - 1u > LH_U32_T_MAX || tables_end - 1u > LH_U32_T_MAX ||
        (directory_base < tables_end && tables_base < directory_end))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < CNOR_X86_PAGE_ENTRIES; ++i)
    {
        directory[i] = 0;
    }
    state->directory = directory;
    state->tables = tables;
    state->capacity = capacity;
    state->used = 0;
    state->active = lh_bool_false;
    backend->map = map_page;
    backend->unmap = unmap_page;
    backend->lookup = lookup_page;
    backend->context = state;
    return lh_bool_true;
}

lh_bool_t
cnor_x86_paging_activate(cnor_x86_paging_t *state)
{
    if (!state || state->active)
    {
        return lh_bool_false;
    }
    cnor_x86_paging_enable_register((lh_u32_t)(lh_uaddr_t)state->directory);
    state->active = lh_bool_true;
    return lh_bool_true;
}

void
cnor_x86_paging_deactivate(cnor_x86_paging_t *state)
{
    if (state && state->active)
    {
        cnor_x86_paging_disable_register();
        state->active = lh_bool_false;
    }
}

lh_bool_t
cnor_x86_paging_select(void *previous, void *next)
{
    cnor_x86_paging_t *old = previous;
    cnor_x86_paging_t *new_space = next;
    if ((old && !old->active) || (new_space && new_space->active))
    {
        return lh_bool_false;
    }
    if (!new_space)
    {
        cnor_x86_paging_deactivate(old);
        return lh_bool_true;
    }
    if (!old)
    {
        return cnor_x86_paging_activate(new_space);
    }
    cnor_x86_paging_switch_register((lh_u32_t)(lh_uaddr_t)new_space->directory);
    old->active = lh_bool_false;
    new_space->active = lh_bool_true;
    return lh_bool_true;
}

lh_bool_t
cnor_x86_paging_protect_identity(cnor_x86_paging_t *state, lh_u32_t address, lh_bool_t writable)
{
    if (!state || !state->active || (address & (CNOR_X86_PAGE_SIZE - 1u)))
    {
        return lh_bool_false;
    }
    volatile lh_u32_t *table = table_at(state, address);
    if (!table)
    {
        return lh_bool_false;
    }
    lh_usize_t index = page_index(address);
    lh_u32_t entry = table[index];
    if (!(entry & CNOR_X86_PAGE_PRESENT) || (entry & CNOR_X86_FRAME_MASK) != address ||
        (entry & CNOR_X86_PAGE_USER))
    {
        return lh_bool_false;
    }
    table[index] = (entry & ~CNOR_X86_PAGE_WRITABLE) | (writable ? CNOR_X86_PAGE_WRITABLE : 0u);
    cnor_x86_paging_invalidate(address);
    return lh_bool_true;
}
