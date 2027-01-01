/**
 * @file
 * @brief Validation of the ext2 superblock.
 */
#include "lh/core/math/ops.h"
#include "cnor/fs/ext2/superblock.h"
#include "cnor/fs/ext2/format.h"
#include "cnor/fs/block.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_fs_ext2_super_parse(const lh_u8_t *data, cnor_fs_ext2_super_t *super)
{
    if (!data || !super)
    {
        return lh_bool_false;
    }
    lh_u32_t compat = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_FEATURE_COMPAT);
    lh_u32_t incompat = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_FEATURE_INCOMPAT);
    lh_u32_t ro_compat = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_FEATURE_RO_COMPAT);
    if (lh_bit_unpack_le16(data + CNOR_FS_EXT2_SUPER_MAGIC_OFFSET) != CNOR_FS_EXT2_SUPER_MAGIC ||
        (compat & ~CNOR_FS_EXT2_COMPAT_SUPPORTED) ||
        (incompat & ~CNOR_FS_EXT2_INCOMPAT_SUPPORTED) ||
        (ro_compat & ~CNOR_FS_EXT2_RO_COMPAT_SUPPORTED))
    {
        return lh_bool_false;
    }
    lh_u32_t shift = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_LOG_BLOCK_SIZE);
    lh_u32_t cluster_shift = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_LOG_CLUSTER_SIZE);
    if (shift > 2u || cluster_shift != shift)
    {
        return lh_bool_false;
    }
    lh_u32_t block_bytes = CNOR_FS_EXT2_BLOCK_MIN << shift;
    lh_u32_t block_shift;
    lh_u32_t inode_bytes = lh_bit_unpack_le16(data + CNOR_FS_EXT2_SUPER_INODE_SIZE);
    lh_u32_t revision = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_REVISION);
    if (inode_bytes < CNOR_FS_EXT2_INODE_MIN || inode_bytes > CNOR_FS_EXT2_INODE_MAX ||
        !lh_math_is_power_of_two(inode_bytes) || (block_bytes % inode_bytes) || revision > 1u ||
        !cnor_fs_block_shift(block_bytes, &block_shift))
    {
        return lh_bool_false;
    }
    lh_u32_t inodes_count = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_INODES_COUNT);
    lh_u32_t blocks_count = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_BLOCKS_COUNT);
    lh_u32_t first_data_block = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_FIRST_DATA_BLOCK);
    lh_u32_t blocks_per_group = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_BLOCKS_PER_GROUP);
    lh_u32_t inodes_per_group = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_INODES_PER_GROUP);
    lh_u32_t first_inode = lh_bit_unpack_le32(data + CNOR_FS_EXT2_SUPER_FIRST_INODE);
    if (!inodes_count || !blocks_count || first_data_block >= blocks_count ||
        !lh_math_is_power_of_two(blocks_per_group) || !inodes_per_group ||
        first_inode < CNOR_FS_EXT2_FIRST_INODE_MIN || first_inode >= inodes_count)
    {
        return lh_bool_false;
    }
    lh_u32_t data_blocks = blocks_count - first_data_block;
    lh_u32_t groups = (data_blocks + blocks_per_group - 1u) / blocks_per_group;
    if (!groups || (lh_u64_t)inodes_count > (lh_u64_t)groups * inodes_per_group)
    {
        return lh_bool_false;
    }
    super->inodes_count = inodes_count;
    super->blocks_count = blocks_count;
    super->first_data_block = first_data_block;
    super->block_bytes = block_bytes;
    super->block_shift = block_shift;
    super->blocks_per_group = blocks_per_group;
    super->inodes_per_group = inodes_per_group;
    super->groups = groups;
    super->first_inode = first_inode;
    super->inode_bytes = inode_bytes;
    super->revision = revision;
    super->feature_compat = compat;
    super->feature_incompat = incompat;
    super->feature_ro_compat = ro_compat;
    return lh_bool_true;
}
