/**
 * @file
 * @brief Block group descriptors of an ext2 filesystem.
 */
#include "cnor/fs/ext2/group.h"
#include "cnor/fs/ext2/format.h"
#include "lh/bit/endian.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_fs_ext2_group_read(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                        lh_uint32_t group, cnor_fs_ext2_group_t *result)
{
    if (!reader || !super || !result || group >= super->groups)
    {
        return LH_FALSE;
    }
    lh_uint64_t table = (lh_uint64_t)super->first_data_block + 1u;
    lh_uint64_t offset = (lh_uint64_t)group * CNOR_FS_EXT2_GROUP_BYTES;
    lh_uint64_t block = table + offset / super->block_bytes;
    if (block >= super->blocks_count)
    {
        return LH_FALSE;
    }
    lh_uint64_t address = block * super->block_bytes + offset % super->block_bytes;
    lh_uint8_t bytes[CNOR_FS_EXT2_GROUP_BYTES];
    if (!cnor_fs_ext2_read(reader, address, bytes, sizeof(bytes)))
    {
        return LH_FALSE;
    }
    lh_uint32_t block_bitmap = lh_bit_endian_read_le32(bytes);
    lh_uint32_t inode_bitmap = lh_bit_endian_read_le32(bytes + 4);
    lh_uint32_t inode_table = lh_bit_endian_read_le32(bytes + 8);
    lh_uint64_t table_blocks =
        ((lh_uint64_t)super->inodes_per_group * super->inode_bytes + super->block_bytes - 1u) /
        super->block_bytes;
    if (block_bitmap >= super->blocks_count || inode_bitmap >= super->blocks_count ||
        inode_table >= super->blocks_count || table_blocks > super->blocks_count - inode_table)
    {
        return LH_FALSE;
    }
    result->block_bitmap = block_bitmap;
    result->inode_bitmap = inode_bitmap;
    result->inode_table = inode_table;
    return LH_TRUE;
}
