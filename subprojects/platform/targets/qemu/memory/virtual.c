/**
 * @file
 * @brief Verify active alias reads, writes and translation invalidation.
 */
#include "targets/qemu/memory/virtual.h"
#include "targets/qemu/memory/layout.h"
#include <stdint.h>
#include <stdbool.h>

bool
cnor_qemu_virtual_probe(cnor_virtual_t *space, uint64_t first, uint64_t second)
{
    uint64_t alias = CNOR_QEMU_VIRTUAL_ALIAS;
    uint64_t offset = CNOR_QEMU_VIRTUAL_OFFSET;
    volatile uint32_t *first_word = (volatile uint32_t *)(uintptr_t)(first + offset);
    volatile uint32_t *second_word = (volatile uint32_t *)(uintptr_t)(second + offset);
    volatile uint32_t *alias_word = (volatile uint32_t *)(uintptr_t)(alias + offset);
    cnor_virtual_mapping_t translation;
    *first_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;
    *second_word = CNOR_QEMU_MEMORY_PATTERN_SECOND;
    if (!cnor_virtual_lookup(space, alias + offset, &translation) ||
        translation.physical != first + offset || !translation.writable ||
        *alias_word != CNOR_QEMU_MEMORY_PATTERN_FIRST ||
        cnor_virtual_map(space, alias, second, true))
    {
        return false;
    }
    *alias_word = CNOR_QEMU_MEMORY_PATTERN_SECOND;
    if (*first_word != CNOR_QEMU_MEMORY_PATTERN_SECOND || !cnor_virtual_unmap(space, alias) ||
        cnor_virtual_lookup(space, alias, &translation) ||
        !cnor_virtual_map(space, alias, second, false))
    {
        return false;
    }
    *first_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;
    if (!cnor_virtual_lookup(space, alias + offset, &translation) ||
        translation.physical != second + offset || translation.writable ||
        *alias_word != CNOR_QEMU_MEMORY_PATTERN_SECOND || !cnor_virtual_unmap(space, alias) ||
        !cnor_virtual_map(space, alias, second, true))
    {
        return false;
    }
    *alias_word = CNOR_QEMU_MEMORY_PATTERN_FIRST;
    return *second_word == CNOR_QEMU_MEMORY_PATTERN_FIRST &&
           *first_word == CNOR_QEMU_MEMORY_PATTERN_FIRST && cnor_virtual_unmap(space, alias) &&
           !cnor_virtual_lookup(space, alias, &translation);
}

bool
cnor_qemu_map_image(cnor_virtual_t *space, uint64_t start, uint64_t end)
{
    if (!space || start >= end || !space->page_size)
    {
        return false;
    }
    uint64_t address = start & ~(uint64_t)(space->page_size - 1u);
    while (address < end)
    {
        if (!cnor_virtual_map(space, address, address, true))
        {
            return false;
        }
        if (address > UINT64_MAX - space->page_size)
        {
            break;
        }
        address += space->page_size;
    }
    return true;
}
