/**
 * @file
 * @brief Decode the card's big-endian attribute directory and capacity.
 */
#include "cnor/fs/mstick/attributes.h"
#include "cnor/fs/mstick/format.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_fs_mstick_system_offset(const lh_u8_t *sector, lh_u32_t *offset)
{
    if (!sector || !offset || lh_bit_unpack_be16(sector) != CNOR_FS_MSTICK_ATTR_SIGNATURE)
    {
        return lh_bool_false;
    }
    lh_u32_t count = sector[CNOR_FS_MSTICK_ATTR_COUNT];
    if (!count || count > (CNOR_FS_MSTICK_SECTOR - CNOR_FS_MSTICK_ATTR_FIRST) /
                              CNOR_FS_MSTICK_ATTR_ENTRY_BYTES)
    {
        return lh_bool_false;
    }
    lh_bool_t found = lh_bool_false;
    lh_u32_t position = 0;
    for (lh_u32_t i = 0; i < count; ++i)
    {
        const lh_u8_t *entry =
            sector + CNOR_FS_MSTICK_ATTR_FIRST + i * CNOR_FS_MSTICK_ATTR_ENTRY_BYTES;
        if (entry[CNOR_FS_MSTICK_ATTR_ID] == CNOR_FS_MSTICK_ATTR_SYSINFO)
        {
            lh_u32_t at = lh_bit_unpack_be32(entry);
            lh_u32_t size = lh_bit_unpack_be32(entry + CNOR_FS_MSTICK_ATTR_SIZE);
            if (found || size < CNOR_FS_MSTICK_SYSINFO_BYTES ||
                at < CNOR_FS_MSTICK_ATTR_FIRST + count * CNOR_FS_MSTICK_ATTR_ENTRY_BYTES ||
                at >= CNOR_FS_MSTICK_ATTRIBUTE_LIMIT || size > CNOR_FS_MSTICK_ATTRIBUTE_LIMIT - at)
            {
                return lh_bool_false;
            }
            position = at;
            found = lh_bool_true;
        }
    }
    if (found)
    {
        *offset = position;
    }
    return found;
}

lh_bool_t
cnor_fs_mstick_system_capacity(const lh_u8_t *info, lh_u32_t *sectors)
{
    if (!info || !sectors ||
        lh_bit_unpack_be16(info + CNOR_FS_MSTICK_SYSINFO_UNIT_SIZE) != CNOR_FS_MSTICK_SECTOR)
    {
        return lh_bool_false;
    }
    lh_u32_t blocks = lh_bit_unpack_be16(info + CNOR_FS_MSTICK_SYSINFO_BLOCK_COUNT);
    lh_u32_t user = lh_bit_unpack_be16(info + CNOR_FS_MSTICK_SYSINFO_USER_COUNT);
    lh_u32_t unit = lh_bit_unpack_be16(info + CNOR_FS_MSTICK_SYSINFO_BLOCK_SIZE);
    if (!unit || !user || user > blocks)
    {
        return lh_bool_false;
    }
    *sectors = user * unit;
    return lh_bool_true;
}
