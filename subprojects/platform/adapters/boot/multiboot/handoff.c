/**
 * @file
 * @brief Translate Multiboot v1 information into the CNOR boot contract.
 */
#include "adapters/boot/multiboot/handoff.h"
#include "adapters/boot/multiboot/layout.h"
#include "adapters/boot/multiboot/memory.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

bool
cnor_multiboot_handoff(uint32_t magic, uint32_t information, cnor_memory_range_t *ranges,
                       size_t capacity, cnor_boot_info_t *boot, cnor_multiboot_storage_t *storage)
{
    if (!boot || !storage || magic != CNOR_MULTIBOOT_LOADER_MAGIC || !information ||
        information > UINT32_MAX - CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET - sizeof(uint32_t))
    {
        return false;
    }
    const uint8_t *info = (const uint8_t *)(uintptr_t)information;
    uint32_t flags = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_FLAGS_OFFSET);
    if (!(flags & CNOR_MULTIBOOT_MAP_FLAG) ||
        ((flags & CNOR_MULTIBOOT_MODULES_FLAG) &&
         cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MODULE_COUNT_OFFSET)))
    {
        return false;
    }
    uint32_t map_length = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MAP_LENGTH_OFFSET);
    uint32_t map_address = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET);
    size_t count;
    if (!map_address || map_length > UINT32_MAX - map_address ||
        !cnor_multiboot_memory_decode((const uint8_t *)(uintptr_t)map_address, map_length, ranges,
                                      capacity, &count))
    {
        return false;
    }
    boot->version = CNOR_BOOT_VERSION;
    boot->memory = ranges;
    boot->memory_count = count;
    boot->framebuffer = NULL;
    storage->information.base = information;
    storage->information.size = CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET + sizeof(uint32_t);
    storage->map.base = map_address;
    storage->map.size = map_length;
    return true;
}
