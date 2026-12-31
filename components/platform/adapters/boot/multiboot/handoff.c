/**
 * @file
 * @brief Translate Multiboot v1 information into the CNOR boot contract.
 */
#include "adapters/boot/multiboot/handoff.h"
#include "adapters/boot/multiboot/layout.h"
#include "adapters/boot/multiboot/memory.h"
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/types.h"
#include "lh/address/types.h"
#include "lh/types/boolean.h"
#include "lh/types/null.h"

lh_bool_t
cnor_multiboot_handoff(lh_uint32_t magic, lh_uint32_t information, cnor_memory_range_t *ranges,
                       lh_size_t capacity, cnor_boot_info_t *boot,
                       cnor_multiboot_storage_t *storage)
{
    if (!boot || !storage || magic != CNOR_MULTIBOOT_LOADER_MAGIC || !information ||
        information > LH_UINT32_MAX - CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET - sizeof(lh_uint32_t))
    {
        return LH_FALSE;
    }
    const lh_uint8_t *info = (const lh_uint8_t *)(lh_uintptr_t)information;
    lh_uint32_t flags = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_FLAGS_OFFSET);
    if (!(flags & CNOR_MULTIBOOT_MAP_FLAG) ||
        ((flags & CNOR_MULTIBOOT_MODULES_FLAG) &&
         cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MODULE_COUNT_OFFSET)))
    {
        return LH_FALSE;
    }
    lh_uint32_t map_length = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MAP_LENGTH_OFFSET);
    lh_uint32_t map_address = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET);
    lh_size_t count;
    if (!map_address || map_length > LH_UINT32_MAX - map_address ||
        !cnor_multiboot_memory_decode((const lh_uint8_t *)(lh_uintptr_t)map_address, map_length,
                                      ranges, capacity, &count))
    {
        return LH_FALSE;
    }
    boot->version = CNOR_BOOT_VERSION;
    boot->memory = ranges;
    boot->memory_count = count;
    boot->framebuffer = LH_NULL;
    storage->information.base = information;
    storage->information.size = CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET + sizeof(lh_uint32_t);
    storage->map.base = map_address;
    storage->map.size = map_length;
    return LH_TRUE;
}
