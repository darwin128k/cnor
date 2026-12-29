/**
 * @file
 * @brief Decode the card's big-endian attribute directory and capacity.
 */
#include "adapters/storage/mstick/attributes.h"
#include "adapters/storage/mstick/format.h"

/**
 * @brief Read an unaligned big-endian word.
 * @param[in] data Two readable bytes.
 * @return Decoded word.
 */
static uint16_t
word(const uint8_t *data)
{
    return (uint16_t)(((uint16_t)data[0] << CNOR_MSTICK_BYTE_SHIFT) | data[1]);
}

/**
 * @brief Read an unaligned big-endian double word.
 * @param[in] data Four readable bytes.
 * @return Decoded double word.
 */
static uint32_t
dword(const uint8_t *data)
{
    return ((uint32_t)word(data) << (CNOR_MSTICK_BYTE_SHIFT * sizeof(uint16_t))) |
           word(data + sizeof(uint16_t));
}

bool
cnor_mstick_system_offset(const uint8_t *sector, uint32_t *offset)
{
    if (!sector || !offset || word(sector) != CNOR_MSTICK_ATTR_SIGNATURE)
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
            uint32_t at = dword(entry);
            uint32_t size = dword(entry + CNOR_MSTICK_ATTR_SIZE);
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
    if (!info || !sectors || word(info + CNOR_MSTICK_SYSINFO_UNIT_SIZE) != CNOR_MSTICK_SECTOR)
    {
        return false;
    }
    uint32_t blocks = word(info + CNOR_MSTICK_SYSINFO_BLOCK_COUNT);
    uint32_t user = word(info + CNOR_MSTICK_SYSINFO_USER_COUNT);
    uint32_t unit = word(info + CNOR_MSTICK_SYSINFO_BLOCK_SIZE);
    if (!unit || !user || user > blocks)
    {
        return false;
    }
    *sectors = user * unit;
    return true;
}
