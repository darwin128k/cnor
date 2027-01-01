/**
 * @file
 * @brief Block group descriptors of an ext2 filesystem.
 */
#include "cnor/fs/ext2/group.h"
#include "cnor/fs/ext2/format.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/util/addr.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_fs_ext2_group_read(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                        lh_u32_t group, cnor_fs_ext2_group_t *result)
{
    if (!reader || !super || !result || group >= super->groups)
    {
        return lh_bool_false;
    }
    lh_u64_t table = (lh_u64_t)super->first_data_block + 1u;
    lh_u64_t offset = (lh_u64_t)group * CNOR_FS_EXT2_GROUP_BYTES;
    lh_u64_t block = table + (offset >> super->block_shift);
    if (block >= super->blocks_count)
    {
        return lh_bool_false;
    }
    lh_u64_t address =
        block * super->block_bytes + lh_addr_align_by_offset(offset, super->block_bytes);
    lh_u8_t bytes[CNOR_FS_EXT2_GROUP_BYTES];
    if (!cnor_fs_ext2_read(reader, address, bytes, sizeof(bytes)))
    {
        return lh_bool_false;
    }
    lh_u32_t block_bitmap = lh_bit_unpack_le32(bytes);
    lh_u32_t inode_bitmap = lh_bit_unpack_le32(bytes + 4);
    lh_u32_t inode_table = lh_bit_unpack_le32(bytes + 8);
    lh_u64_t table_blocks =
        ((lh_u64_t)super->inodes_per_group * super->inode_bytes + super->block_bytes - 1u) >>
        super->block_shift;
    if (block_bitmap >= super->blocks_count || inode_bitmap >= super->blocks_count ||
        inode_table >= super->blocks_count || table_blocks > super->blocks_count - inode_table)
    {
        return lh_bool_false;
    }
    result->block_bitmap = block_bitmap;
    result->inode_bitmap = inode_bitmap;
    result->inode_table = inode_table;
    return lh_bool_true;
}
