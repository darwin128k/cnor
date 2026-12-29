/**
 * @file
 * @brief Checked primary partition discovery without filesystem knowledge.
 */
#include "adapters/storage/mbr/mbr.h"
#include "adapters/storage/mbr/format.h"

/**
 * @brief Decode an unaligned little-endian word.
 * @param[in] data Two readable bytes.
 * @return Decoded value.
 */
static uint16_t
word(const uint8_t *data)
{
    return (uint16_t)(data[0] | ((uint16_t)data[1] << CNOR_MBR_BYTE_SHIFT));
}

/**
 * @brief Decode an unaligned little-endian double word.
 * @param[in] data Four readable bytes.
 * @return Decoded value.
 */
static uint32_t
dword(const uint8_t *data)
{
    return (uint32_t)word(data) |
           ((uint32_t)word(data + sizeof(uint16_t)) << (CNOR_MBR_BYTE_SHIFT * sizeof(uint16_t)));
}

/**
 * @brief Test whether an entry is a container, not a regular partition.
 * @param[in] type MBR type byte.
 * @return true for extended or protective entries.
 */
static bool
container(uint8_t type)
{
    return type == CNOR_MBR_EXTENDED || type == CNOR_MBR_EXTENDED_LBA ||
           type == CNOR_MBR_EXTENDED_LINUX || type == CNOR_MBR_PROTECTIVE;
}

bool
cnor_mbr_read(const cnor_block_t *block, unsigned index, cnor_mbr_partition_t *partition,
              uint8_t *scratch, size_t scratch_size)
{
    uint64_t capacity;
    uint32_t shift;
    if (!partition || !scratch || index >= CNOR_MBR_ENTRIES ||
        !cnor_block_capacity(block, &capacity) || block->geometry.bytes < CNOR_MBR_BYTES ||
        !cnor_block_shift(block->geometry.bytes, &shift) ||
        !cnor_block_read(block, 0, 1, scratch, scratch_size) ||
        word(scratch + CNOR_MBR_SIGNATURE_OFFSET) != CNOR_MBR_SIGNATURE)
    {
        return false;
    }
    cnor_mbr_partition_t entries[CNOR_MBR_ENTRIES];
    for (unsigned i = 0; i < CNOR_MBR_ENTRIES; ++i)
    {
        const uint8_t *entry = scratch + CNOR_MBR_TABLE_OFFSET + i * CNOR_MBR_ENTRY_BYTES;
        uint8_t type = entry[CNOR_MBR_TYPE_OFFSET];
        uint32_t first = dword(entry + CNOR_MBR_FIRST_OFFSET);
        uint32_t count = dword(entry + CNOR_MBR_COUNT_OFFSET);
        uint64_t base = (uint64_t)first << shift;
        uint64_t length = (uint64_t)count << shift;
        if (entry[0] && entry[0] != CNOR_MBR_BOOTABLE)
        {
            return false;
        }
        if (type ? (!first || !count || base > capacity || length > capacity - base)
                 : (first || count || entry[0]))
        {
            return false;
        }
        if (type)
        {
            for (unsigned j = 0; j < i; ++j)
            {
                if (entries[j].type && base < entries[j].base + entries[j].length &&
                    entries[j].base < base + length)
                {
                    return false;
                }
            }
        }
        entries[i].type = type;
        entries[i].base = base;
        entries[i].length = length;
    }
    if (!entries[index].type || container(entries[index].type))
    {
        return false;
    }
    partition->type = entries[index].type;
    partition->base = entries[index].base;
    partition->length = entries[index].length;
    return true;
}
