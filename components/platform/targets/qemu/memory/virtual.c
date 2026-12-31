/**
 * @file
 * @brief Verify active alias reads, writes and translation invalidation.
 */
#include "targets/qemu/memory/virtual.h"
#include "targets/qemu/memory/layout.h"
#include "cnor/types/numeric.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_qemu_virtual_probe(cnor_virtual_t *space, cnor_uint64_t first, cnor_uint64_t second)
{
    cnor_uint64_t alias = CNOR_QEMU_VIRTUAL_ALIAS;
    cnor_uint64_t offset = CNOR_QEMU_VIRTUAL_OFFSET;
    volatile cnor_uint32_t *first_word = (volatile cnor_uint32_t *)(cnor_uintptr_t)(first + offset);
    volatile cnor_uint32_t *second_word =
        (volatile cnor_uint32_t *)(cnor_uintptr_t)(second + offset);
    volatile cnor_uint32_t *alias_word = (volatile cnor_uint32_t *)(cnor_uintptr_t)(alias + offset);
    cnor_virtual_mapping_t translation;
    *first_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;
    *second_word = CNOR_QEMU_MEMORY_PATTERN_SECOND;
    if (!cnor_virtual_lookup(space, alias + offset, &translation) ||
        translation.physical != first + offset || !translation.writable ||
        *alias_word != CNOR_QEMU_MEMORY_PATTERN_FIRST ||
        cnor_virtual_map(space, alias, second, CNOR_TRUE))
    {
        return CNOR_FALSE;
    }
    *alias_word = CNOR_QEMU_MEMORY_PATTERN_SECOND;
    if (*first_word != CNOR_QEMU_MEMORY_PATTERN_SECOND || !cnor_virtual_unmap(space, alias) ||
        cnor_virtual_lookup(space, alias, &translation) ||
        !cnor_virtual_map(space, alias, second, CNOR_FALSE))
    {
        return CNOR_FALSE;
    }
    *first_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;
    if (!cnor_virtual_lookup(space, alias + offset, &translation) ||
        translation.physical != second + offset || translation.writable ||
        *alias_word != CNOR_QEMU_MEMORY_PATTERN_SECOND || !cnor_virtual_unmap(space, alias) ||
        !cnor_virtual_map(space, alias, second, CNOR_TRUE))
    {
        return CNOR_FALSE;
    }
    *alias_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;
    return *second_word == CNOR_QEMU_MEMORY_PATTERN_FIRST &&
           *first_word == CNOR_QEMU_MEMORY_PATTERN_FIRST && cnor_virtual_unmap(space, alias) &&
           !cnor_virtual_lookup(space, alias, &translation);
}

cnor_bool_t
cnor_qemu_map_image(cnor_virtual_t *space, cnor_uint64_t start, cnor_uint64_t end)
{
    if (!space || start >= end || !space->page_size)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t address = start & ~(cnor_uint64_t)(space->page_size - 1u);
    while (address < end)
    {
        if (!cnor_virtual_map(space, address, address, CNOR_TRUE))
        {
            return CNOR_FALSE;
        }
        if (address > CNOR_UINT64_MAX - space->page_size)
        {
            break;
        }
        address += space->page_size;
    }
    return CNOR_TRUE;
}
