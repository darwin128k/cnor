/**
 * @file
 * @brief Checked primary partition discovery without filesystem knowledge.
 */
#include "cnor/fs/mbr.h"
#include "cnor/fs/mbr/format.h"
#include "lh/core/bit/endian.h"
#include "lh/core/util/interval.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Test whether an entry is a container, not a regular partition.
 * @param[in] type MBR type byte.
 * @return true for extended or protective entries.
 */
static lh_bool_t
container(lh_u8_t type)
{
    return type == CNOR_FS_MBR_EXTENDED || type == CNOR_FS_MBR_EXTENDED_LBA ||
           type == CNOR_FS_MBR_EXTENDED_LINUX || type == CNOR_FS_MBR_PROTECTIVE;
}

lh_bool_t
cnor_fs_mbr_read(const cnor_fs_block_t *block, unsigned index, cnor_fs_mbr_partition_t *partition,
                 lh_u8_t *scratch, lh_usize_t scratch_size)
{
    lh_u64_t capacity;
    lh_u32_t shift;
    if (!partition || !scratch || index >= CNOR_FS_MBR_ENTRIES ||
        !cnor_fs_block_capacity(block, &capacity) || block->geometry.bytes < CNOR_FS_MBR_BYTES ||
        !cnor_fs_block_shift(block->geometry.bytes, &shift) ||
        !cnor_fs_block_read(block, 0, 1, scratch, scratch_size) ||
        lh_bit_unpack_le16(scratch + CNOR_FS_MBR_SIGNATURE_OFFSET) != CNOR_FS_MBR_SIGNATURE)
    {
        return lh_bool_false;
    }
    cnor_fs_mbr_partition_t entries[CNOR_FS_MBR_ENTRIES];
    for (unsigned i = 0; i < CNOR_FS_MBR_ENTRIES; ++i)
    {
        const lh_u8_t *entry = scratch + CNOR_FS_MBR_TABLE_OFFSET + i * CNOR_FS_MBR_ENTRY_BYTES;
        lh_u8_t type = entry[CNOR_FS_MBR_TYPE_OFFSET];
        lh_u32_t first = lh_bit_unpack_le32(entry + CNOR_FS_MBR_FIRST_OFFSET);
        lh_u32_t count = lh_bit_unpack_le32(entry + CNOR_FS_MBR_COUNT_OFFSET);
        lh_u64_t base = (lh_u64_t)first << shift;
        lh_u64_t length = (lh_u64_t)count << shift;
        if (entry[0] && entry[0] != CNOR_FS_MBR_BOOTABLE)
        {
            return lh_bool_false;
        }
        if (type ? (!first || !count ||
                    !lh_interval_ropen_contains_range_by_size(0u, capacity, base, length))
                 : (first || count || entry[0]))
        {
            return lh_bool_false;
        }
        if (type)
        {
            for (unsigned j = 0; j < i; ++j)
            {
                if (entries[j].type && base < entries[j].base + entries[j].length &&
                    entries[j].base < base + length)
                {
                    return lh_bool_false;
                }
            }
        }
        entries[i].type = type;
        entries[i].base = base;
        entries[i].length = length;
    }
    if (!entries[index].type || container(entries[index].type))
    {
        return lh_bool_false;
    }
    partition->type = entries[index].type;
    partition->base = entries[index].base;
    partition->length = entries[index].length;
    return lh_bool_true;
}
