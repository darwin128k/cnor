/**
 * @file
 * @brief Decode the card's big-endian attribute directory and capacity.
 */
#include "adapters/storage/mstick/attributes.h"
#include "adapters/storage/mstick/format.h"
#include "cnor/binary.h"

bool
cnor_mstick_system_offset(const uint8_t *sector, uint32_t *offset)
{
    if (!sector || !offset || cnor_binary_read_be16(sector) != CNOR_MSTICK_ATTR_SIGNATURE)
    {
        return false;
    }
    uint32_t count = sector[CNOR_MSTICK_ATTR_COUNT];
    if (!count ||
        count > (CNOR_MSTICK_SECTOR - CNOR_MSTICK_ATTR_FIRST) / CNOR_MSTICK_ATTR_ENTRY_BYTES)
    {
        return false;
    }
    bool found = false;
    uint32_t position = 0;
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint8_t *entry = sector + CNOR_MSTICK_ATTR_FIRST + i * CNOR_MSTICK_ATTR_ENTRY_BYTES;
        if (entry[CNOR_MSTICK_ATTR_ID] == CNOR_MSTICK_ATTR_SYSINFO)
        {
            uint32_t at = cnor_binary_read_be32(entry);
            uint32_t size = cnor_binary_read_be32(entry + CNOR_MSTICK_ATTR_SIZE);
            if (found || size < CNOR_MSTICK_SYSINFO_BYTES ||
                at < CNOR_MSTICK_ATTR_FIRST + count * CNOR_MSTICK_ATTR_ENTRY_BYTES ||
                at >= CNOR_MSTICK_ATTRIBUTE_LIMIT || size > CNOR_MSTICK_ATTRIBUTE_LIMIT - at)
            {
                return false;
            }
            position = at;
            found = true;
        }
    }
    if (found)
    {
        *offset = position;
    }
    return found;
}

bool
cnor_mstick_system_capacity(const uint8_t *info, uint32_t *sectors)
{
    if (!info || !sectors ||
        cnor_binary_read_be16(info + CNOR_MSTICK_SYSINFO_UNIT_SIZE) != CNOR_MSTICK_SECTOR)
    {
        return false;
    }
    uint32_t blocks = cnor_binary_read_be16(info + CNOR_MSTICK_SYSINFO_BLOCK_COUNT);
    uint32_t user = cnor_binary_read_be16(info + CNOR_MSTICK_SYSINFO_USER_COUNT);
    uint32_t unit = cnor_binary_read_be16(info + CNOR_MSTICK_SYSINFO_BLOCK_SIZE);
    if (!unit || !user || user > blocks)
    {
        return false;
    }
    *sectors = user * unit;
    return true;
}
