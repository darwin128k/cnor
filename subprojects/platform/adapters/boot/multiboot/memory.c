/**
 * @file
 * @brief Decode and validate Multiboot v1 memory map records.
 */
#include "adapters/boot/multiboot/memory.h"
#include "adapters/boot/multiboot/layout.h"
#include "cnor/boot.h"
#include "cnor/binary.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_uint32_t
cnor_multiboot_read_u32(const cnor_uint8_t *data)
{
    return cnor_binary_read_le32(data);
}

cnor_bool_t
cnor_multiboot_memory_decode(const cnor_uint8_t *data, cnor_size_t length,
                             cnor_memory_range_t *ranges, cnor_size_t capacity, cnor_size_t *count)
{
    if (!count)
    {
        return CNOR_FALSE;
    }
    *count = 0;
    if (!data || !length || !ranges)
    {
        return CNOR_FALSE;
    }
    cnor_size_t position = 0;
    cnor_size_t used = 0;
    while (position < length)
    {
        if (length - position < CNOR_MULTIBOOT_ENTRY_PREFIX)
        {
            return CNOR_FALSE;
        }
        const cnor_uint8_t *record = data + position;
        cnor_uint32_t payload = cnor_multiboot_read_u32(record);
        if (payload < CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN ||
            payload > length - position - CNOR_MULTIBOOT_ENTRY_PREFIX || used == capacity)
        {
            return CNOR_FALSE;
        }

        cnor_memory_range_t range;
        range.base = cnor_binary_read_le64(record + CNOR_MULTIBOOT_ENTRY_BASE_OFFSET);
        range.size = cnor_binary_read_le64(record + CNOR_MULTIBOOT_ENTRY_LENGTH_OFFSET);
        range.kind = cnor_multiboot_read_u32(record + CNOR_MULTIBOOT_ENTRY_TYPE_OFFSET) ==
                             CNOR_MULTIBOOT_MEMORY_AVAILABLE
                         ? CNOR_MEMORY_AVAILABLE
                         : CNOR_MEMORY_RESERVED;
        cnor_size_t slot = used;
        while (slot && ranges[slot - 1].base > range.base)
        {
            ranges[slot] = ranges[slot - 1];
            --slot;
        }
        ranges[slot] = range;
        ++used;
        position += CNOR_MULTIBOOT_ENTRY_PREFIX + (cnor_size_t)payload;
    }
    cnor_boot_info_t info = {CNOR_BOOT_VERSION, ranges, used, CNOR_NULL};
    if (!cnor_boot_validate(&info))
    {
        return CNOR_FALSE;
    }
    *count = used;
    return CNOR_TRUE;
}
