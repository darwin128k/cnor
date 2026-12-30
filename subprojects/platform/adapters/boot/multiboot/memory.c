/**
 * @file
 * @brief Decode and validate Multiboot v1 memory map records.
 */
#include "adapters/boot/multiboot/memory.h"
#include "adapters/boot/multiboot/layout.h"
#include "cnor/boot.h"
#include "cnor/binary.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

uint32_t
cnor_multiboot_read_u32(const uint8_t *data)
{
    return cnor_binary_read_le32(data);
}

bool
cnor_multiboot_memory_decode(const uint8_t *data, size_t length, cnor_memory_range_t *ranges,
                             size_t capacity, size_t *count)
{
    if (!count)
    {
        return false;
    }
    *count = 0;
    if (!data || !length || !ranges)
    {
        return false;
    }
    size_t position = 0;
    size_t used = 0;
    while (position < length)
    {
        if (length - position < CNOR_MULTIBOOT_ENTRY_PREFIX)
        {
            return false;
        }
        const uint8_t *record = data + position;
        uint32_t payload = cnor_multiboot_read_u32(record);
        if (payload < CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN ||
            payload > length - position - CNOR_MULTIBOOT_ENTRY_PREFIX || used == capacity)
        {
            return false;
        }

        cnor_memory_range_t range;
        range.base = cnor_binary_read_le64(record + CNOR_MULTIBOOT_ENTRY_BASE_OFFSET);
        range.size = cnor_binary_read_le64(record + CNOR_MULTIBOOT_ENTRY_LENGTH_OFFSET);
        range.kind = cnor_multiboot_read_u32(record + CNOR_MULTIBOOT_ENTRY_TYPE_OFFSET) ==
                             CNOR_MULTIBOOT_MEMORY_AVAILABLE
                         ? CNOR_MEMORY_AVAILABLE
                         : CNOR_MEMORY_RESERVED;
        size_t slot = used;
        while (slot && ranges[slot - 1].base > range.base)
        {
            ranges[slot] = ranges[slot - 1];
            --slot;
        }
        ranges[slot] = range;
        ++used;
        position += CNOR_MULTIBOOT_ENTRY_PREFIX + (size_t)payload;
    }
    cnor_boot_info_t info = {CNOR_BOOT_VERSION, ranges, used, NULL};
    if (!cnor_boot_validate(&info))
    {
        return false;
    }
    *count = used;
    return true;
}
