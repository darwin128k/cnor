/**
 * @file
 * @brief Inode records and block mapping of an ext2 filesystem.
 */
#include "cnor/fs/ext2/inode.h"
#include "cnor/fs/ext2/group.h"
#include "cnor/fs/ext2/format.h"
#include "lh/bit/endian.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_fs_ext2_inode_read(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                        lh_uint32_t number, cnor_fs_ext2_inode_t *result)
{
    if (!reader || !super || !result || !number || number > super->inodes_count)
    {
        return LH_FALSE;
    }
    lh_uint32_t index = number - 1u;
    lh_uint32_t group = index / super->inodes_per_group;
    lh_uint32_t position = index % super->inodes_per_group;
    cnor_fs_ext2_group_t descriptor;
    if (!cnor_fs_ext2_group_read(reader, super, group, &descriptor))
    {
        return LH_FALSE;
    }
    lh_uint64_t offset = (lh_uint64_t)position * super->inode_bytes;
    lh_uint64_t block = (lh_uint64_t)descriptor.inode_table + offset / super->block_bytes;
    if (block >= super->blocks_count)
    {
        return LH_FALSE;
    }
    lh_uint64_t address = block * super->block_bytes + offset % super->block_bytes;
    lh_uint8_t bytes[CNOR_FS_EXT2_INODE_MAX];
    if (!cnor_fs_ext2_read(reader, address, bytes, super->inode_bytes))
    {
        return LH_FALSE;
    }
    lh_uint16_t mode = lh_bit_endian_read_le16(bytes + CNOR_FS_EXT2_INODE_MODE);
    lh_uint32_t flags = lh_bit_endian_read_le32(bytes + CNOR_FS_EXT2_INODE_FLAGS);
    if (flags & CNOR_FS_EXT2_INODE_REJECTED)
    {
        return LH_FALSE;
    }
    lh_uint32_t low = lh_bit_endian_read_le32(bytes + CNOR_FS_EXT2_INODE_SIZE);
    lh_uint32_t high = lh_bit_endian_read_le32(bytes + CNOR_FS_EXT2_INODE_SIZE_HIGH);
    lh_uint64_t size = low;
    if ((mode & CNOR_FS_EXT2_MODE_FORMAT) == CNOR_FS_EXT2_MODE_REGULAR)
    {
        size |= (lh_uint64_t)high << 32u;
    }
    cnor_fs_ext2_inode_t inode;
    inode.mode = mode;
    inode.flags = flags;
    inode.size = size;
    inode.links = lh_bit_endian_read_le16(bytes + CNOR_FS_EXT2_INODE_LINKS);
    for (lh_size_t i = 0; i < CNOR_FS_EXT2_INODE_BLOCKS; ++i)
    {
        lh_uint32_t block =
            lh_bit_endian_read_le32(bytes + CNOR_FS_EXT2_INODE_BLOCK + i * sizeof(lh_uint32_t));
        if (block >= super->blocks_count)
        {
            return LH_FALSE;
        }
        inode.blocks[i] = block;
    }
    *result = inode;
    return LH_TRUE;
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
pointer(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super, lh_uint32_t block,
        lh_uint32_t index, lh_uint32_t *pointer)
{
    lh_uint32_t pointers = super->block_bytes / 4u;
    if (block >= super->blocks_count || index >= pointers)
    {
        return LH_FALSE;
    }
    lh_uint64_t address = (lh_uint64_t)block * super->block_bytes + index * 4u;
    lh_uint8_t bytes[4];
    if (!cnor_fs_ext2_read(reader, address, bytes, sizeof(bytes)))
    {
        return LH_FALSE;
    }
    lh_uint32_t value = lh_bit_endian_read_le32(bytes);
    if (value >= super->blocks_count)
    {
        return LH_FALSE;
    }
    *pointer = value;
    return LH_TRUE;
}

lh_bool_t
cnor_fs_ext2_inode_map(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                       const cnor_fs_ext2_inode_t *inode, lh_uint32_t logical,
                       lh_uint32_t *physical)
{
    if (!reader || !super || !inode || !physical)
    {
        return LH_FALSE;
    }
    lh_uint32_t pointers = super->block_bytes / 4u;
    if (logical < CNOR_FS_EXT2_DIRECT_BLOCKS)
    {
        *physical = inode->blocks[logical];
        return LH_TRUE;
    }
    lh_uint32_t remaining = logical - CNOR_FS_EXT2_DIRECT_BLOCKS;
    if (remaining < pointers)
    {
        if (!inode->blocks[12])
        {
            *physical = 0;
            return LH_TRUE;
        }
        return pointer(reader, super, inode->blocks[12], remaining, physical);
    }
    remaining -= pointers;
    if (remaining / pointers >= pointers)
    {
        /* A third level of indirection is not supported. */
        return LH_FALSE;
    }
    if (!inode->blocks[13])
    {
        *physical = 0;
        return LH_TRUE;
    }
    lh_uint32_t table;
    if (!pointer(reader, super, inode->blocks[13], remaining / pointers, &table))
    {
        return LH_FALSE;
    }
    if (!table)
    {
        /* The pointer table of this range is a hole. */
        *physical = 0;
        return LH_TRUE;
    }
    return pointer(reader, super, table, remaining % pointers, physical);
}

lh_bool_t
cnor_fs_ext2_inode_kind(const cnor_fs_ext2_inode_t *inode, lh_bool_t *directory)
{
    if (!inode || !directory)
    {
        return LH_FALSE;
    }
    lh_uint32_t format = inode->mode & CNOR_FS_EXT2_MODE_FORMAT;
    if (format == CNOR_FS_EXT2_MODE_REGULAR)
    {
        *directory = LH_FALSE;
        return LH_TRUE;
    }
    if (format == CNOR_FS_EXT2_MODE_DIRECTORY)
    {
        *directory = LH_TRUE;
        return LH_TRUE;
    }
    return LH_FALSE;
}
