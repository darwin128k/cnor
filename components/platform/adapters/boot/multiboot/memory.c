/**
 * @file
 * @brief Decode and validate Multiboot v1 memory map records.
 */
#include "adapters/boot/multiboot/memory.h"
#include "adapters/boot/multiboot/layout.h"
#include "cnor/boot.h"
#include "lh/bit/endian.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"
#include "lh/null.h"

lh_uint32_t
cnor_multiboot_read_u32(const lh_uint8_t *data)
{
    return lh_bit_endian_read_le32(data);
}

lh_bool_t
cnor_multiboot_memory_decode(const lh_uint8_t *data, lh_size_t length, cnor_memory_range_t *ranges,
                             lh_size_t capacity, lh_size_t *count)
{
    if (!count)
    {
        return LH_FALSE;
    }
    *count = 0;
    if (!data || !length || !ranges)
    {
        return LH_FALSE;
    }
    lh_size_t position = 0;
    lh_size_t used = 0;
    while (position < length)
    {
        if (length - position < CNOR_MULTIBOOT_ENTRY_PREFIX)
        {
            return LH_FALSE;
        }
        const lh_uint8_t *record = data + position;
        lh_uint32_t payload = cnor_multiboot_read_u32(record);
        if (payload < CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN ||
            payload > length - position - CNOR_MULTIBOOT_ENTRY_PREFIX || used == capacity)
        {
            return LH_FALSE;
        }

        cnor_memory_range_t range;
        range.base = lh_bit_endian_read_le64(record + CNOR_MULTIBOOT_ENTRY_BASE_OFFSET);
        range.size = lh_bit_endian_read_le64(record + CNOR_MULTIBOOT_ENTRY_LENGTH_OFFSET);
        range.kind = cnor_multiboot_read_u32(record + CNOR_MULTIBOOT_ENTRY_TYPE_OFFSET) ==
                             CNOR_MULTIBOOT_MEMORY_AVAILABLE
                         ? CNOR_MEMORY_AVAILABLE
                         : CNOR_MEMORY_RESERVED;
        lh_size_t slot = used;
        while (slot && ranges[slot - 1].base > range.base)
        {
            ranges[slot] = ranges[slot - 1];
            --slot;
        }
        ranges[slot] = range;
        ++used;
        position += CNOR_MULTIBOOT_ENTRY_PREFIX + (lh_size_t)payload;
    }
    cnor_boot_info_t info = {CNOR_BOOT_VERSION, ranges, used, LH_NULL};
    if (!cnor_boot_validate(&info))
    {
        return LH_FALSE;
    }
    *count = used;
    return LH_TRUE;
}
