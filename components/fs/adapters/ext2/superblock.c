/**
 * @file
 * @brief Validation of the ext2 superblock.
 */
#include "cnor/fs/ext2/superblock.h"
#include "cnor/fs/ext2/format.h"
#include "lh/binary.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief Test whether a count is a positive power of two.
 * @param[in] value Count to test.
 * @return true for a positive power of two.
 */
static lh_bool_t
power_of_two(lh_uint32_t value)
{
    return value && !(value & (value - 1u));
}

lh_bool_t
cnor_fs_ext2_super_parse(const lh_uint8_t *data, cnor_fs_ext2_super_t *super)
{
    if (!data || !super)
    {
        return LH_FALSE;
    }
    lh_uint32_t compat = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_FEATURE_COMPAT);
    lh_uint32_t incompat = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_FEATURE_INCOMPAT);
    lh_uint32_t ro_compat = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_FEATURE_RO_COMPAT);
    if (lh_binary_read_le16(data + CNOR_FS_EXT2_SUPER_MAGIC_OFFSET) != CNOR_FS_EXT2_SUPER_MAGIC ||
        (compat & ~CNOR_FS_EXT2_COMPAT_SUPPORTED) ||
        (incompat & ~CNOR_FS_EXT2_INCOMPAT_SUPPORTED) ||
        (ro_compat & ~CNOR_FS_EXT2_RO_COMPAT_SUPPORTED))
    {
        return LH_FALSE;
    }
    lh_uint32_t shift = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_LOG_BLOCK_SIZE);
    lh_uint32_t cluster_shift = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_LOG_CLUSTER_SIZE);
    if (shift > 2u || cluster_shift != shift)
    {
        return LH_FALSE;
    }
    lh_uint32_t block_bytes = CNOR_FS_EXT2_BLOCK_MIN << shift;
    lh_uint32_t inode_bytes = lh_binary_read_le16(data + CNOR_FS_EXT2_SUPER_INODE_SIZE);
    lh_uint32_t revision = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_REVISION);
    if (inode_bytes < CNOR_FS_EXT2_INODE_MIN || inode_bytes > CNOR_FS_EXT2_INODE_MAX ||
        (inode_bytes & (inode_bytes - 1u)) || (block_bytes % inode_bytes) || revision > 1u)
    {
        return LH_FALSE;
    }
    lh_uint32_t inodes_count = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_INODES_COUNT);
    lh_uint32_t blocks_count = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_BLOCKS_COUNT);
    lh_uint32_t first_data_block = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_FIRST_DATA_BLOCK);
    lh_uint32_t blocks_per_group = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_BLOCKS_PER_GROUP);
    lh_uint32_t inodes_per_group = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_INODES_PER_GROUP);
    lh_uint32_t first_inode = lh_binary_read_le32(data + CNOR_FS_EXT2_SUPER_FIRST_INODE);
    if (!inodes_count || !blocks_count || first_data_block >= blocks_count ||
        !power_of_two(blocks_per_group) || !inodes_per_group ||
        first_inode < CNOR_FS_EXT2_FIRST_INODE_MIN || first_inode >= inodes_count)
    {
        return LH_FALSE;
    }
    lh_uint32_t data_blocks = blocks_count - first_data_block;
    lh_uint32_t groups = (data_blocks + blocks_per_group - 1u) / blocks_per_group;
    if (!groups || (lh_uint64_t)inodes_count > (lh_uint64_t)groups * inodes_per_group)
    {
        return LH_FALSE;
    }
    super->inodes_count = inodes_count;
    super->blocks_count = blocks_count;
    super->first_data_block = first_data_block;
    super->block_bytes = block_bytes;
    super->block_shift = shift;
    super->blocks_per_group = blocks_per_group;
    super->inodes_per_group = inodes_per_group;
    super->groups = groups;
    super->first_inode = first_inode;
    super->inode_bytes = inode_bytes;
    super->revision = revision;
    super->feature_compat = compat;
    super->feature_incompat = incompat;
    super->feature_ro_compat = ro_compat;
    return LH_TRUE;
}
