/**
 * @file
 * @brief Checked primary partition discovery without filesystem knowledge.
 */
#include "cnor/fs/mbr.h"
#include "cnor/fs/mbr/format.h"
#include "lh/bit/endian.h"
#include "lh/math/range.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief Test whether an entry is a container, not a regular partition.
 * @param[in] type MBR type byte.
 * @return true for extended or protective entries.
 */
static lh_bool_t
container(lh_uint8_t type)
{
    return type == CNOR_FS_MBR_EXTENDED || type == CNOR_FS_MBR_EXTENDED_LBA ||
           type == CNOR_FS_MBR_EXTENDED_LINUX || type == CNOR_FS_MBR_PROTECTIVE;
}

lh_bool_t
cnor_fs_mbr_read(const cnor_fs_block_t *block, unsigned index, cnor_fs_mbr_partition_t *partition,
                 lh_uint8_t *scratch, lh_size_t scratch_size)
{
    lh_uint64_t capacity;
    lh_uint32_t shift;
    if (!partition || !scratch || index >= CNOR_FS_MBR_ENTRIES ||
        !cnor_fs_block_capacity(block, &capacity) || block->geometry.bytes < CNOR_FS_MBR_BYTES ||
        !cnor_fs_block_shift(block->geometry.bytes, &shift) ||
        !cnor_fs_block_read(block, 0, 1, scratch, scratch_size) ||
        lh_bit_endian_read_le16(scratch + CNOR_FS_MBR_SIGNATURE_OFFSET) != CNOR_FS_MBR_SIGNATURE)
    {
        return LH_FALSE;
    }
    cnor_fs_mbr_partition_t entries[CNOR_FS_MBR_ENTRIES];
    for (unsigned i = 0; i < CNOR_FS_MBR_ENTRIES; ++i)
    {
        const lh_uint8_t *entry = scratch + CNOR_FS_MBR_TABLE_OFFSET + i * CNOR_FS_MBR_ENTRY_BYTES;
        lh_uint8_t type = entry[CNOR_FS_MBR_TYPE_OFFSET];
        lh_uint32_t first = lh_bit_endian_read_le32(entry + CNOR_FS_MBR_FIRST_OFFSET);
        lh_uint32_t count = lh_bit_endian_read_le32(entry + CNOR_FS_MBR_COUNT_OFFSET);
        lh_uint64_t base = (lh_uint64_t)first << shift;
        lh_uint64_t length = (lh_uint64_t)count << shift;
        if (entry[0] && entry[0] != CNOR_FS_MBR_BOOTABLE)
        {
            return LH_FALSE;
        }
        if (type ? (!first || !count || !lh_math_range_u64(capacity, base, length))
                 : (first || count || entry[0]))
        {
            return LH_FALSE;
        }
        if (type)
        {
            for (unsigned j = 0; j < i; ++j)
            {
                if (entries[j].type && base < entries[j].base + entries[j].length &&
                    entries[j].base < base + length)
                {
                    return LH_FALSE;
                }
            }
        }
        entries[i].type = type;
        entries[i].base = base;
        entries[i].length = length;
    }
    if (!entries[index].type || container(entries[index].type))
    {
        return LH_FALSE;
    }
    partition->type = entries[index].type;
    partition->base = entries[index].base;
    partition->length = entries[index].length;
    return LH_TRUE;
}
