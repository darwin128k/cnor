/**
 * @file
 * @brief Inode records and block mapping of an ext2 filesystem.
 */
#include "adapters/storage/ext2/inode.h"
#include "adapters/storage/ext2/group.h"
#include "adapters/storage/ext2/format.h"
#include "cnor/binary.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_ext2_inode_read(const cnor_ext2_reader_t *reader, const cnor_ext2_super_t *super,
                     cnor_uint32_t number, cnor_ext2_inode_t *result)
{
    if (!reader || !super || !result || !number || number > super->inodes_count)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t index = number - 1u;
    cnor_uint32_t group = index / super->inodes_per_group;
    cnor_uint32_t position = index % super->inodes_per_group;
    cnor_ext2_group_t descriptor;
    if (!cnor_ext2_group_read(reader, super, group, &descriptor))
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t offset = (cnor_uint64_t)position * super->inode_bytes;
    cnor_uint64_t block = (cnor_uint64_t)descriptor.inode_table + offset / super->block_bytes;
    if (block >= super->blocks_count)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t address = block * super->block_bytes + offset % super->block_bytes;
    cnor_uint8_t bytes[CNOR_EXT2_INODE_MAX];
    if (!cnor_ext2_read(reader, address, bytes, super->inode_bytes))
    {
        return CNOR_FALSE;
    }
    cnor_uint16_t mode = cnor_binary_read_le16(bytes + CNOR_EXT2_INODE_MODE);
    cnor_uint32_t flags = cnor_binary_read_le32(bytes + CNOR_EXT2_INODE_FLAGS);
    if (flags & CNOR_EXT2_INODE_REJECTED)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t low = cnor_binary_read_le32(bytes + CNOR_EXT2_INODE_SIZE);
    cnor_uint32_t high = cnor_binary_read_le32(bytes + CNOR_EXT2_INODE_SIZE_HIGH);
    cnor_uint64_t size = low;
    if ((mode & CNOR_EXT2_MODE_FORMAT) == CNOR_EXT2_MODE_REGULAR)
    {
        size |= (cnor_uint64_t)high << 32u;
    }
    cnor_ext2_inode_t inode;
    inode.mode = mode;
    inode.flags = flags;
    inode.size = size;
    inode.links = cnor_binary_read_le16(bytes + CNOR_EXT2_INODE_LINKS);
    for (cnor_size_t i = 0; i < CNOR_EXT2_INODE_BLOCKS; ++i)
    {
        cnor_uint32_t block = cnor_binary_read_le32(bytes + CNOR_EXT2_INODE_BLOCK +
                                                     i * sizeof(cnor_uint32_t));
        if (block >= super->blocks_count)
        {
            return CNOR_FALSE;
        }
        inode.blocks[i] = block;
    }
    *result = inode;
    return CNOR_TRUE;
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
static cnor_bool_t
pointer(const cnor_ext2_reader_t *reader, const cnor_ext2_super_t *super, cnor_uint32_t block,
        cnor_uint32_t index, cnor_uint32_t *pointer)
{
    cnor_uint32_t pointers = super->block_bytes / 4u;
    if (block >= super->blocks_count || index >= pointers)
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t address = (cnor_uint64_t)block * super->block_bytes + index * 4u;
    cnor_uint8_t bytes[4];
    if (!cnor_ext2_read(reader, address, bytes, sizeof(bytes)))
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t value = cnor_binary_read_le32(bytes);
    if (value >= super->blocks_count)
    {
        return CNOR_FALSE;
    }
    *pointer = value;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_ext2_inode_map(const cnor_ext2_reader_t *reader, const cnor_ext2_super_t *super,
                    const cnor_ext2_inode_t *inode, cnor_uint32_t logical, cnor_uint32_t *physical)
{
    if (!reader || !super || !inode || !physical)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t pointers = super->block_bytes / 4u;
    if (logical < CNOR_EXT2_DIRECT_BLOCKS)
    {
        *physical = inode->blocks[logical];
        return CNOR_TRUE;
    }
    cnor_uint32_t remaining = logical - CNOR_EXT2_DIRECT_BLOCKS;
    if (remaining < pointers)
    {
        if (!inode->blocks[12])
        {
            *physical = 0;
            return CNOR_TRUE;
        }
        return pointer(reader, super, inode->blocks[12], remaining, physical);
    }
    remaining -= pointers;
    if (remaining / pointers >= pointers)
    {
        /* A third level of indirection is not supported. */
        return CNOR_FALSE;
    }
    if (!inode->blocks[13])
    {
        *physical = 0;
        return CNOR_TRUE;
    }
    cnor_uint32_t table;
    if (!pointer(reader, super, inode->blocks[13], remaining / pointers, &table))
    {
        return CNOR_FALSE;
    }
    if (!table)
    {
        /* The pointer table of this range is a hole. */
        *physical = 0;
        return CNOR_TRUE;
    }
    return pointer(reader, super, table, remaining % pointers, physical);
}

cnor_bool_t
cnor_ext2_inode_kind(const cnor_ext2_inode_t *inode, cnor_bool_t *directory)
{
    if (!inode || !directory)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t format = inode->mode & CNOR_EXT2_MODE_FORMAT;
    if (format == CNOR_EXT2_MODE_REGULAR)
    {
        *directory = CNOR_FALSE;
        return CNOR_TRUE;
    }
    if (format == CNOR_EXT2_MODE_DIRECTORY)
    {
        *directory = CNOR_TRUE;
        return CNOR_TRUE;
    }
    return CNOR_FALSE;
}
