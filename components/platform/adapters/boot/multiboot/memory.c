/**
 * @file
 * @brief Decode and validate Multiboot v1 memory map records.
 */
#include "adapters/boot/multiboot/memory.h"
#include "adapters/boot/multiboot/layout.h"
#include "cnor/boot.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

lh_u32_t
cnor_multiboot_read_u32(const lh_u8_t *data)
{
    return lh_bit_unpack_le32(data);
}

lh_bool_t
cnor_multiboot_memory_decode(const lh_u8_t *data, lh_usize_t length, cnor_memory_range_t *ranges,
                             lh_usize_t capacity, lh_usize_t *count)
{
    if (!count)
    {
        return lh_bool_false;
    }
    *count = 0;
    if (!data || !length || !ranges)
    {
        return lh_bool_false;
    }
    lh_usize_t position = 0;
    lh_usize_t used = 0;
    while (position < length)
    {
        if (length - position < CNOR_MULTIBOOT_ENTRY_PREFIX)
        {
            return lh_bool_false;
        }
        const lh_u8_t *record = data + position;
        lh_u32_t payload = cnor_multiboot_read_u32(record);
        if (payload < CNOR_MULTIBOOT_ENTRY_PAYLOAD_MIN ||
            payload > length - position - CNOR_MULTIBOOT_ENTRY_PREFIX || used == capacity)
        {
            return lh_bool_false;
        }

        cnor_memory_range_t range;
        range.base = lh_bit_unpack_le64(record + CNOR_MULTIBOOT_ENTRY_BASE_OFFSET);
        range.size = lh_bit_unpack_le64(record + CNOR_MULTIBOOT_ENTRY_LENGTH_OFFSET);
        range.kind = cnor_multiboot_read_u32(record + CNOR_MULTIBOOT_ENTRY_TYPE_OFFSET) ==
                             CNOR_MULTIBOOT_MEMORY_AVAILABLE
                         ? CNOR_MEMORY_AVAILABLE
                         : CNOR_MEMORY_RESERVED;
        lh_usize_t slot = used;
        while (slot && ranges[slot - 1].base > range.base)
        {
            ranges[slot] = ranges[slot - 1];
            --slot;
        }
        ranges[slot] = range;
        ++used;
        position += CNOR_MULTIBOOT_ENTRY_PREFIX + (lh_usize_t)payload;
    }
    cnor_boot_info_t info = {CNOR_BOOT_VERSION, ranges, used, lh_null};
    if (!cnor_boot_validate(&info))
    {
        return lh_bool_false;
    }
    *count = used;
    return lh_bool_true;
}
