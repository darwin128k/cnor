/**
 * @file
 * @brief Block group descriptors of an ext2 filesystem.
 */
#include "adapters/storage/ext2/group.h"
#include "adapters/storage/ext2/format.h"
#include "cnor/binary.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_ext2_group_read(const cnor_ext2_reader_t *reader, const cnor_ext2_super_t *super,
                     cnor_uint32_t group, cnor_ext2_group_t *result)
{
    if (!reader || !super || !result || group >= super->groups)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t table = (cnor_uint64_t)super->first_data_block + 1u;
    cnor_uint64_t offset = (cnor_uint64_t)group * CNOR_EXT2_GROUP_BYTES;
    cnor_uint64_t block = table + offset / super->block_bytes;
    if (block >= super->blocks_count)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t address = block * super->block_bytes + offset % super->block_bytes;
    cnor_uint8_t bytes[CNOR_EXT2_GROUP_BYTES];
    if (!cnor_ext2_read(reader, address, bytes, sizeof(bytes)))
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t block_bitmap = cnor_binary_read_le32(bytes);
    cnor_uint32_t inode_bitmap = cnor_binary_read_le32(bytes + 4);
    cnor_uint32_t inode_table = cnor_binary_read_le32(bytes + 8);
    cnor_uint64_t table_blocks =
        ((cnor_uint64_t)super->inodes_per_group * super->inode_bytes + super->block_bytes - 1u) /
        super->block_bytes;
    if (block_bitmap >= super->blocks_count || inode_bitmap >= super->blocks_count ||
        inode_table >= super->blocks_count || table_blocks > super->blocks_count - inode_table)
    {
        return CNOR_FALSE;
    }
    result->block_bitmap = block_bitmap;
    result->inode_bitmap = inode_bitmap;
    result->inode_table = inode_table;
    return CNOR_TRUE;
}
