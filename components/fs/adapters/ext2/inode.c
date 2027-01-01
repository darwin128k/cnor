/**
 * @file
 * @brief Inode records and block mapping of an ext2 filesystem.
 */
#include "cnor/fs/ext2/inode.h"
#include "cnor/fs/ext2/group.h"
#include "cnor/fs/ext2/format.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/memory/std.h"
#include "lh/core/size.h"
#include "lh/core/util/addr.h"
#include "lh/core/bool.h"
#include "lh/core/numeric/fixed/limits.h"

lh_bool_t
cnor_fs_ext2_inode_read(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                        lh_u32_t number, cnor_fs_ext2_inode_t *result)
{
    if (!reader || !super || !result || !number || number > super->inodes_count)
    {
        return lh_bool_false;
    }
    lh_u32_t index = number - 1u;
    lh_u32_t group = index / super->inodes_per_group;
    lh_u32_t position = index % super->inodes_per_group;
    cnor_fs_ext2_group_t descriptor;
    if (!cnor_fs_ext2_group_read(reader, super, group, &descriptor))
    {
        return lh_bool_false;
    }
    lh_u64_t offset = (lh_u64_t)position * super->inode_bytes;
    lh_u64_t block = (lh_u64_t)descriptor.inode_table + (offset >> super->block_shift);
    if (block >= super->blocks_count)
    {
        return lh_bool_false;
    }
    lh_u64_t address =
        block * super->block_bytes + lh_addr_align_by_offset(offset, super->block_bytes);
    lh_u8_t bytes[CNOR_FS_EXT2_INODE_MAX];
    if (!cnor_fs_ext2_read(reader, address, bytes, super->inode_bytes))
    {
        return lh_bool_false;
    }
    lh_u16_t mode = lh_bit_unpack_le16(bytes + CNOR_FS_EXT2_INODE_MODE);
    lh_u32_t flags = lh_bit_unpack_le32(bytes + CNOR_FS_EXT2_INODE_FLAGS);
    if (flags & CNOR_FS_EXT2_INODE_REJECTED)
    {
        return lh_bool_false;
    }
    lh_u32_t low = lh_bit_unpack_le32(bytes + CNOR_FS_EXT2_INODE_SIZE);
    lh_u32_t high = lh_bit_unpack_le32(bytes + CNOR_FS_EXT2_INODE_SIZE_HIGH);
    lh_u64_t size = low;
    if ((mode & CNOR_FS_EXT2_MODE_FORMAT) == CNOR_FS_EXT2_MODE_REGULAR)
    {
        size |= (lh_u64_t)high << 32u;
    }
    cnor_fs_ext2_inode_t inode;
    inode.mode = mode;
    inode.flags = flags;
    inode.size = size;
    lh_u32_t written = lh_bit_unpack_le32(bytes + CNOR_FS_EXT2_INODE_WRITTEN);
    /* The word is signed: its upper half lies before 1970. */
    inode.written =
        written > (lh_u32_t)LH_S32_T_MAX ? (lh_s64_t)written - LH_U32_T_MAX - 1 : (lh_s64_t)written;
    inode.links = lh_bit_unpack_le16(bytes + CNOR_FS_EXT2_INODE_LINKS);
    for (lh_usize_t i = 0; i < CNOR_FS_EXT2_INODE_BLOCKS; ++i)
    {
        lh_u32_t block =
            lh_bit_unpack_le32(bytes + CNOR_FS_EXT2_INODE_BLOCK + i * sizeof(lh_u32_t));
        if (block >= super->blocks_count)
        {
            return lh_bool_false;
        }
        inode.blocks[i] = block;
    }
    lh_memory_std_copy(result, &inode, sizeof(inode));
    return lh_bool_true;
}

/**
 * @brief Read one block pointer of an indirect block.
 * @param[in] reader Live volume view.
 * @param[in] super Checked filesystem geometry.
 * @param[in] block Block holding the pointers.
 * @param[in] index Zero-based pointer index.
 * @param[out] pointer Writable block number, unchanged on failure.
 * @return true for a readable pointer inside the filesystem.
 */
static lh_bool_t
pointer(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super, lh_u32_t block,
        lh_u32_t index, lh_u32_t *pointer)
{
    lh_u32_t pointers = super->block_bytes / 4u;
    if (block >= super->blocks_count || index >= pointers)
    {
        return lh_bool_false;
    }
    lh_u64_t address = (lh_u64_t)block * super->block_bytes + index * 4u;
    lh_u8_t bytes[4];
    if (!cnor_fs_ext2_read(reader, address, bytes, sizeof(bytes)))
    {
        return lh_bool_false;
    }
    lh_u32_t value = lh_bit_unpack_le32(bytes);
    if (value >= super->blocks_count)
    {
        return lh_bool_false;
    }
    *pointer = value;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_ext2_inode_map(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                       const cnor_fs_ext2_inode_t *inode, lh_u32_t logical, lh_u32_t *physical)
{
    if (!reader || !super || !inode || !physical)
    {
        return lh_bool_false;
    }
    lh_u32_t pointers = super->block_bytes / 4u;
    if (logical < CNOR_FS_EXT2_DIRECT_BLOCKS)
    {
        *physical = inode->blocks[logical];
        return lh_bool_true;
    }
    lh_u32_t remaining = logical - CNOR_FS_EXT2_DIRECT_BLOCKS;
    if (remaining < pointers)
    {
        if (!inode->blocks[12])
        {
            *physical = 0;
            return lh_bool_true;
        }
        return pointer(reader, super, inode->blocks[12], remaining, physical);
    }
    remaining -= pointers;
    if (remaining / pointers >= pointers)
    {
        /* A third level of indirection is not supported. */
        return lh_bool_false;
    }
    if (!inode->blocks[13])
    {
        *physical = 0;
        return lh_bool_true;
    }
    lh_u32_t table;
    if (!pointer(reader, super, inode->blocks[13], remaining / pointers, &table))
    {
        return lh_bool_false;
    }
    if (!table)
    {
        /* The pointer table of this range is a hole. */
        *physical = 0;
        return lh_bool_true;
    }
    return pointer(reader, super, table, remaining % pointers, physical);
}

lh_bool_t
cnor_fs_ext2_inode_kind(const cnor_fs_ext2_inode_t *inode, lh_bool_t *directory)
{
    if (!inode || !directory)
    {
        return lh_bool_false;
    }
    lh_u32_t format = inode->mode & CNOR_FS_EXT2_MODE_FORMAT;
    if (format == CNOR_FS_EXT2_MODE_REGULAR)
    {
        *directory = lh_bool_false;
        return lh_bool_true;
    }
    if (format == CNOR_FS_EXT2_MODE_DIRECTORY)
    {
        *directory = lh_bool_true;
        return lh_bool_true;
    }
    return lh_bool_false;
}
