/**
 * @file
 * @brief Translate Multiboot v1 information into the CNOR boot contract.
 */
#include "adapters/boot/multiboot/handoff.h"
#include "adapters/boot/multiboot/layout.h"
#include "adapters/boot/multiboot/memory.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_bool_t
cnor_multiboot_handoff(lh_u32_t magic, lh_u32_t information, cnor_memory_range_t *ranges,
                       lh_usize_t capacity, cnor_boot_info_t *boot,
                       cnor_multiboot_storage_t *storage)
{
    if (!boot || !storage || magic != CNOR_MULTIBOOT_LOADER_MAGIC || !information ||
        information > LH_U32_T_MAX - CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET - sizeof(lh_u32_t))
    {
        return lh_bool_false;
    }
    const lh_u8_t *info = (const lh_u8_t *)(lh_uaddr_t)information;
    lh_u32_t flags = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_FLAGS_OFFSET);
    if (!(flags & CNOR_MULTIBOOT_MAP_FLAG) ||
        ((flags & CNOR_MULTIBOOT_MODULES_FLAG) &&
         cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MODULE_COUNT_OFFSET)))
    {
        return lh_bool_false;
    }
    lh_u32_t map_length = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MAP_LENGTH_OFFSET);
    lh_u32_t map_address = cnor_multiboot_read_u32(info + CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET);
    lh_usize_t count;
    if (!map_address || map_length > LH_U32_T_MAX - map_address ||
        !cnor_multiboot_memory_decode((const lh_u8_t *)(lh_uaddr_t)map_address, map_length, ranges,
                                      capacity, &count))
    {
        return lh_bool_false;
    }
    boot->version = CNOR_BOOT_VERSION;
    boot->memory = ranges;
    boot->memory_count = count;
    boot->framebuffer = lh_null;
    storage->information.base = information;
    storage->information.size = CNOR_MULTIBOOT_MAP_ADDRESS_OFFSET + sizeof(lh_u32_t);
    storage->map.base = map_address;
    storage->map.size = map_length;
    return lh_bool_true;
}
