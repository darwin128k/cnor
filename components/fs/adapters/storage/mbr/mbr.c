/**
 * @file
 * @brief Checked primary partition discovery without filesystem knowledge.
 */
#include "adapters/storage/mbr/mbr.h"
#include "adapters/storage/mbr/format.h"
#include "cnor/binary.h"
#include "cnor/math.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Test whether an entry is a container, not a regular partition.
 * @param[in] type MBR type byte.
 * @return true for extended or protective entries.
 */
static cnor_bool_t
container(cnor_uint8_t type)
{
    return type == CNOR_MBR_EXTENDED || type == CNOR_MBR_EXTENDED_LBA ||
           type == CNOR_MBR_EXTENDED_LINUX || type == CNOR_MBR_PROTECTIVE;
}

cnor_bool_t
cnor_mbr_read(const cnor_block_t *block, unsigned index, cnor_mbr_partition_t *partition,
              cnor_uint8_t *scratch, cnor_size_t scratch_size)
{
    cnor_uint64_t capacity;
    cnor_uint32_t shift;
    if (!partition || !scratch || index >= CNOR_MBR_ENTRIES ||
        !cnor_block_capacity(block, &capacity) || block->geometry.bytes < CNOR_MBR_BYTES ||
        !cnor_block_shift(block->geometry.bytes, &shift) ||
        !cnor_block_read(block, 0, 1, scratch, scratch_size) ||
        cnor_binary_read_le16(scratch + CNOR_MBR_SIGNATURE_OFFSET) != CNOR_MBR_SIGNATURE)
    {
        return CNOR_FALSE;
    }
    cnor_mbr_partition_t entries[CNOR_MBR_ENTRIES];
    for (unsigned i = 0; i < CNOR_MBR_ENTRIES; ++i)
    {
        const cnor_uint8_t *entry = scratch + CNOR_MBR_TABLE_OFFSET + i * CNOR_MBR_ENTRY_BYTES;
        cnor_uint8_t type = entry[CNOR_MBR_TYPE_OFFSET];
        cnor_uint32_t first = cnor_binary_read_le32(entry + CNOR_MBR_FIRST_OFFSET);
        cnor_uint32_t count = cnor_binary_read_le32(entry + CNOR_MBR_COUNT_OFFSET);
        cnor_uint64_t base = (cnor_uint64_t)first << shift;
        cnor_uint64_t length = (cnor_uint64_t)count << shift;
        if (entry[0] && entry[0] != CNOR_MBR_BOOTABLE)
        {
            return CNOR_FALSE;
        }
        if (type ? (!first || !count || !cnor_math_range_u64(capacity, base, length))
                 : (first || count || entry[0]))
        {
            return CNOR_FALSE;
        }
        if (type)
        {
            for (unsigned j = 0; j < i; ++j)
            {
                if (entries[j].type && base < entries[j].base + entries[j].length &&
                    entries[j].base < base + length)
                {
                    return CNOR_FALSE;
                }
            }
        }
        entries[i].type = type;
        entries[i].base = base;
        entries[i].length = length;
    }
    if (!entries[index].type || container(entries[index].type))
    {
        return CNOR_FALSE;
    }
    partition->type = entries[index].type;
    partition->base = entries[index].base;
    partition->length = entries[index].length;
    return CNOR_TRUE;
}
