/**
 * @file
 * @brief Decode the card's big-endian attribute directory and capacity.
 */
#include "cnor/fs/mstick/attributes.h"
#include "cnor/fs/mstick/format.h"
#include "lh/bit/endian.h"
#include "lh/numeric/fixed/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_fs_mstick_system_offset(const lh_uint8_t *sector, lh_uint32_t *offset)
{
    if (!sector || !offset || lh_bit_endian_read_be16(sector) != CNOR_FS_MSTICK_ATTR_SIGNATURE)
    {
        return LH_FALSE;
    }
    lh_uint32_t count = sector[CNOR_FS_MSTICK_ATTR_COUNT];
    if (!count || count > (CNOR_FS_MSTICK_SECTOR - CNOR_FS_MSTICK_ATTR_FIRST) /
                              CNOR_FS_MSTICK_ATTR_ENTRY_BYTES)
    {
        return LH_FALSE;
    }
    lh_bool_t found = LH_FALSE;
    lh_uint32_t position = 0;
    for (lh_uint32_t i = 0; i < count; ++i)
    {
        const lh_uint8_t *entry =
            sector + CNOR_FS_MSTICK_ATTR_FIRST + i * CNOR_FS_MSTICK_ATTR_ENTRY_BYTES;
        if (entry[CNOR_FS_MSTICK_ATTR_ID] == CNOR_FS_MSTICK_ATTR_SYSINFO)
        {
            lh_uint32_t at = lh_bit_endian_read_be32(entry);
            lh_uint32_t size = lh_bit_endian_read_be32(entry + CNOR_FS_MSTICK_ATTR_SIZE);
            if (found || size < CNOR_FS_MSTICK_SYSINFO_BYTES ||
                at < CNOR_FS_MSTICK_ATTR_FIRST + count * CNOR_FS_MSTICK_ATTR_ENTRY_BYTES ||
                at >= CNOR_FS_MSTICK_ATTRIBUTE_LIMIT || size > CNOR_FS_MSTICK_ATTRIBUTE_LIMIT - at)
            {
                return LH_FALSE;
            }
            position = at;
            found = LH_TRUE;
        }
    }
    if (found)
    {
        *offset = position;
    }
    return found;
}

lh_bool_t
cnor_fs_mstick_system_capacity(const lh_uint8_t *info, lh_uint32_t *sectors)
{
    if (!info || !sectors ||
        lh_bit_endian_read_be16(info + CNOR_FS_MSTICK_SYSINFO_UNIT_SIZE) != CNOR_FS_MSTICK_SECTOR)
    {
        return LH_FALSE;
    }
    lh_uint32_t blocks = lh_bit_endian_read_be16(info + CNOR_FS_MSTICK_SYSINFO_BLOCK_COUNT);
    lh_uint32_t user = lh_bit_endian_read_be16(info + CNOR_FS_MSTICK_SYSINFO_USER_COUNT);
    lh_uint32_t unit = lh_bit_endian_read_be16(info + CNOR_FS_MSTICK_SYSINFO_BLOCK_SIZE);
    if (!unit || !user || user > blocks)
    {
        return LH_FALSE;
    }
    *sectors = user * unit;
    return LH_TRUE;
}
