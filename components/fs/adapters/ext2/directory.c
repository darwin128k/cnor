/**
 * @file
 * @brief Linear directory entries of an ext2 filesystem.
 */
#include "cnor/fs/ext2/directory.h"
#include "cnor/fs/ext2/format.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/memory/std.h"
#include "lh/core/size.h"
#include "lh/core/util/addr.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_fs_ext2_directory_next(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                            const cnor_fs_ext2_inode_t *directory, lh_u64_t *offset,
                            cnor_fs_ext2_dirent_t *result)
{
    if (!reader || !super || !directory || !offset || !result)
    {
        return lh_bool_false;
    }
    while (*offset < directory->size)
    {
        lh_u32_t logical = (lh_u32_t)(*offset >> super->block_shift);
        lh_u32_t within = (lh_u32_t)lh_addr_align_by_offset(*offset, super->block_bytes);
        lh_u32_t physical;
        if (!cnor_fs_ext2_inode_map(reader, super, directory, logical, &physical) || !physical)
        {
            return lh_bool_false;
        }
        if (within + CNOR_FS_EXT2_DIR_HEADER_BYTES > super->block_bytes)
        {
            return lh_bool_false;
        }
        lh_u64_t address = (lh_u64_t)physical * super->block_bytes + within;
        lh_u8_t header[CNOR_FS_EXT2_DIR_HEADER_BYTES];
        if (!cnor_fs_ext2_read(reader, address, header, sizeof(header)))
        {
            return lh_bool_false;
        }
        lh_u32_t inode = lh_bit_unpack_le32(header + CNOR_FS_EXT2_DIR_INODE);
        lh_u16_t record = lh_bit_unpack_le16(header + CNOR_FS_EXT2_DIR_RECORD_LENGTH);
        lh_u8_t name_length = header[CNOR_FS_EXT2_DIR_NAME_LENGTH];
        lh_u8_t file_type = header[CNOR_FS_EXT2_DIR_FILE_TYPE];
        if (record < CNOR_FS_EXT2_DIR_RECORD_MIN || (record & 3u) ||
            within + record > super->block_bytes || !name_length ||
            name_length > record - CNOR_FS_EXT2_DIR_HEADER_BYTES)
        {
            return lh_bool_false;
        }
        char name[CNOR_FS_EXT2_NAME_MAX];
        if (!cnor_fs_ext2_read(reader, address + CNOR_FS_EXT2_DIR_NAME, (lh_u8_t *)name,
                               name_length))
        {
            return lh_bool_false;
        }
        *offset += record;
        if (!inode)
        {
            /* The entry keeps its place but names no object. */
            continue;
        }
        if ((name_length == 1u && name[0] == '.') ||
            (name_length == 2u && name[0] == '.' && name[1] == '.'))
        {
            continue;
        }
        result->inode = inode;
        result->file_type = file_type;
        result->name_length = name_length;
        for (lh_usize_t i = 0; i < name_length; ++i)
        {
            result->name[i] = name[i];
        }
        return lh_bool_true;
    }
    return lh_bool_false;
}

lh_bool_t
cnor_fs_ext2_directory_read(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                            const cnor_fs_ext2_inode_t *directory, lh_usize_t index,
                            cnor_fs_ext2_dirent_t *result)
{
    lh_u64_t offset = 0;
    lh_usize_t position = 0;
    if (!reader || !super || !directory || !result)
    {
        return lh_bool_false;
    }
    while (cnor_fs_ext2_directory_next(reader, super, directory, &offset, result))
    {
        if (position == index)
        {
            return lh_bool_true;
        }
        ++position;
    }
    return lh_bool_false;
}

lh_bool_t
cnor_fs_ext2_directory_find(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                            const cnor_fs_ext2_inode_t *directory, const char *name,
                            lh_usize_t length, cnor_fs_ext2_dirent_t *result)
{
    lh_u64_t offset = 0;
    cnor_fs_ext2_dirent_t entry;
    if (!reader || !super || !directory || !name || !length || !result)
    {
        return lh_bool_false;
    }
    while (cnor_fs_ext2_directory_next(reader, super, directory, &offset, &entry))
    {
        if (entry.name_length != length)
        {
            continue;
        }
        lh_usize_t index = 0;
        while (index < length && entry.name[index] == name[index])
        {
            ++index;
        }
        if (index == length)
        {
            lh_memory_std_copy(result, &entry, sizeof(entry));
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}
