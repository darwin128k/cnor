/**
 * @file
 * @brief Decode the card's big-endian attribute directory and capacity.
 */
#include "adapters/storage/mstick/attributes.h"
#include "adapters/storage/mstick/format.h"
#include "cnor/binary.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_mstick_system_offset(const cnor_uint8_t *sector, cnor_uint32_t *offset)
{
    if (!sector || !offset || cnor_binary_read_be16(sector) != CNOR_MSTICK_ATTR_SIGNATURE)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t count = sector[CNOR_MSTICK_ATTR_COUNT];
    if (!count ||
        count > (CNOR_MSTICK_SECTOR - CNOR_MSTICK_ATTR_FIRST) / CNOR_MSTICK_ATTR_ENTRY_BYTES)
    {
        return CNOR_FALSE;
    }
    cnor_bool_t found = CNOR_FALSE;
    cnor_uint32_t position = 0;
    for (cnor_uint32_t i = 0; i < count; ++i)
    {
        const cnor_uint8_t *entry =
            sector + CNOR_MSTICK_ATTR_FIRST + i * CNOR_MSTICK_ATTR_ENTRY_BYTES;
        if (entry[CNOR_MSTICK_ATTR_ID] == CNOR_MSTICK_ATTR_SYSINFO)
        {
            cnor_uint32_t at = cnor_binary_read_be32(entry);
            cnor_uint32_t size = cnor_binary_read_be32(entry + CNOR_MSTICK_ATTR_SIZE);
            if (found || size < CNOR_MSTICK_SYSINFO_BYTES ||
                at < CNOR_MSTICK_ATTR_FIRST + count * CNOR_MSTICK_ATTR_ENTRY_BYTES ||
                at >= CNOR_MSTICK_ATTRIBUTE_LIMIT || size > CNOR_MSTICK_ATTRIBUTE_LIMIT - at)
            {
                return CNOR_FALSE;
            }
            position = at;
            found = CNOR_TRUE;
        }
    }
    if (found)
    {
        *offset = position;
    }
    return found;
}

cnor_bool_t
cnor_mstick_system_capacity(const cnor_uint8_t *info, cnor_uint32_t *sectors)
{
    if (!info || !sectors ||
        cnor_binary_read_be16(info + CNOR_MSTICK_SYSINFO_UNIT_SIZE) != CNOR_MSTICK_SECTOR)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t blocks = cnor_binary_read_be16(info + CNOR_MSTICK_SYSINFO_BLOCK_COUNT);
    cnor_uint32_t user = cnor_binary_read_be16(info + CNOR_MSTICK_SYSINFO_USER_COUNT);
    cnor_uint32_t unit = cnor_binary_read_be16(info + CNOR_MSTICK_SYSINFO_BLOCK_SIZE);
    if (!unit || !user || user > blocks)
    {
        return CNOR_FALSE;
    }
    *sectors = user * unit;
    return CNOR_TRUE;
}
