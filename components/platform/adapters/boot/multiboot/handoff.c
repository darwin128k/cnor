/**
 * @file
 * @brief Translate Multiboot v1 information into the CNOR boot contract.
 */
#include "adapters/boot/multiboot/handoff.h"
#include "adapters/boot/multiboot/layout.h"
#include "adapters/boot/multiboot/memory.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_bool_t
cnor_multiboot_handoff(cnor_uint32_t magic, cnor_uint32_t information, cnor_memory_range_t *ranges,
                       cnor_size_t capacity, cnor_boot_info_t *boot,
                       cnor_multiboot_storage_t *storage)
{
    if (!boot || !storage || magic != CNOR_MULTIBOOT_LOADER_MAGIC || !information ||
        information > CNOR_UINT32_MAX - CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET - sizeof(cnor_uint32_t))
    {
        return CNOR_FALSE;
    }
    const cnor_uint8_t *info = (const cnor_uint8_t *)(cnor_uintptr_t)information;
    cnor_uint32_t flags = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_FLAGS_OFFSET);
    if (!(flags & CNOR_MULTIBOOT_MAP_FLAG) ||
        ((flags & CNOR_MULTIBOOT_MODULES_FLAG) &&
         cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MODULE_COUNT_OFFSET)))
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t map_length = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MAP_LENGTH_OFFSET);
    cnor_uint32_t map_address = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET);
    cnor_size_t count;
    if (!map_address || map_length > CNOR_UINT32_MAX - map_address ||
        !cnor_multiboot_memory_decode((const cnor_uint8_t *)(cnor_uintptr_t)map_address, map_length,
                                      ranges, capacity, &count))
    {
        return CNOR_FALSE;
    }
    boot->version = CNOR_BOOT_VERSION;
    boot->memory = ranges;
    boot->memory_count = count;
    boot->framebuffer = CNOR_NULL;
    storage->information.base = information;
    storage->information.size = CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET + sizeof(cnor_uint32_t);
    storage->map.base = map_address;
    storage->map.size = map_length;
    return CNOR_TRUE;
}
