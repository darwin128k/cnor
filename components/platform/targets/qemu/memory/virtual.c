/**
 * @file
 * @brief Verify active alias reads, writes and translation invalidation.
 */
#include "targets/qemu/memory/virtual.h"
#include "targets/qemu/memory/layout.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_qemu_virtual_probe(cnor_virtual_t *space, lh_u64_t first, lh_u64_t second)
{
    lh_u64_t alias = CNOR_QEMU_VIRTUAL_ALIAS;
    lh_u64_t offset = CNOR_QEMU_VIRTUAL_OFFSET;
    volatile lh_u32_t *first_word = (volatile lh_u32_t *)(lh_uaddr_t)(first + offset);
    volatile lh_u32_t *second_word = (volatile lh_u32_t *)(lh_uaddr_t)(second + offset);
    volatile lh_u32_t *alias_word = (volatile lh_u32_t *)(lh_uaddr_t)(alias + offset);
    cnor_virtual_mapping_t translation;
    *first_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;
    *second_word = CNOR_QEMU_MEMORY_PATTERN_SECOND;
    if (!cnor_virtual_lookup(space, alias + offset, &translation) ||
        translation.physical != first + offset || !translation.writable ||
        *alias_word != CNOR_QEMU_MEMORY_PATTERN_FIRST ||
        cnor_virtual_map(space, alias, second, lh_bool_true))
    {
        return lh_bool_false;
    }
    *alias_word = CNOR_QEMU_MEMORY_PATTERN_SECOND;
    if (*first_word != CNOR_QEMU_MEMORY_PATTERN_SECOND || !cnor_virtual_unmap(space, alias) ||
        cnor_virtual_lookup(space, alias, &translation) ||
        !cnor_virtual_map(space, alias, second, lh_bool_false))
    {
        return lh_bool_false;
    }
    *first_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;
    if (!cnor_virtual_lookup(space, alias + offset, &translation) ||
        translation.physical != second + offset || translation.writable ||
        *alias_word != CNOR_QEMU_MEMORY_PATTERN_SECOND || !cnor_virtual_unmap(space, alias) ||
        !cnor_virtual_map(space, alias, second, lh_bool_true))
    {
        return lh_bool_false;
    }
    *alias_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;
    return *second_word == CNOR_QEMU_MEMORY_PATTERN_FIRST &&
           *first_word == CNOR_QEMU_MEMORY_PATTERN_FIRST && cnor_virtual_unmap(space, alias) &&
           !cnor_virtual_lookup(space, alias, &translation);
}

lh_bool_t
cnor_qemu_map_image(cnor_virtual_t *space, lh_u64_t start, lh_u64_t end)
{
    if (!space || start >= end || !space->page_size)
    {
        return lh_bool_false;
    }
    lh_u64_t address = start & ~(lh_u64_t)(space->page_size - 1u);
    while (address < end)
    {
        if (!cnor_virtual_map(space, address, address, lh_bool_true))
        {
            return lh_bool_false;
        }
        if (address > LH_U64_T_MAX - space->page_size)
        {
            break;
        }
        address += space->page_size;
    }
    return lh_bool_true;
}
