/**
 * @file
 * @brief Linear directory entries of an ext2 filesystem.
 */
#include "cnor/fs/ext2/directory.h"
#include "cnor/fs/ext2/format.h"
#include "lh/bit/endian.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_fs_ext2_directory_next(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                            const cnor_fs_ext2_inode_t *directory, lh_uint64_t *offset,
                            cnor_fs_ext2_dirent_t *result)
{
    if (!reader || !super || !directory || !offset || !result)
    {
        return LH_FALSE;
    }
    while (*offset < directory->size)
    {
        lh_uint32_t logical = (lh_uint32_t)(*offset / super->block_bytes);
        lh_uint32_t within = (lh_uint32_t)(*offset % super->block_bytes);
        lh_uint32_t physical;
        if (!cnor_fs_ext2_inode_map(reader, super, directory, logical, &physical) || !physical)
        {
            return LH_FALSE;
        }
        if (within + CNOR_FS_EXT2_DIR_HEADER_BYTES > super->block_bytes)
        {
            return LH_FALSE;
        }
        lh_uint64_t address = (lh_uint64_t)physical * super->block_bytes + within;
        lh_uint8_t header[CNOR_FS_EXT2_DIR_HEADER_BYTES];
        if (!cnor_fs_ext2_read(reader, address, header, sizeof(header)))
        {
            return LH_FALSE;
        }
        lh_uint32_t inode = lh_bit_endian_read_le32(header + CNOR_FS_EXT2_DIR_INODE);
        lh_uint16_t record = lh_bit_endian_read_le16(header + CNOR_FS_EXT2_DIR_RECORD_LENGTH);
        lh_uint8_t name_length = header[CNOR_FS_EXT2_DIR_NAME_LENGTH];
        lh_uint8_t file_type = header[CNOR_FS_EXT2_DIR_FILE_TYPE];
        if (record < CNOR_FS_EXT2_DIR_RECORD_MIN || (record & 3u) ||
            within + record > super->block_bytes || !name_length ||
            name_length > record - CNOR_FS_EXT2_DIR_HEADER_BYTES)
        {
            return LH_FALSE;
        }
        char name[CNOR_FS_EXT2_NAME_MAX];
        if (!cnor_fs_ext2_read(reader, address + CNOR_FS_EXT2_DIR_NAME, (lh_uint8_t *)name,
                               name_length))
        {
            return LH_FALSE;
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
        for (lh_size_t i = 0; i < name_length; ++i)
        {
            result->name[i] = name[i];
        }
        return LH_TRUE;
    }
    return LH_FALSE;
}

lh_bool_t
cnor_fs_ext2_directory_read(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                            const cnor_fs_ext2_inode_t *directory, lh_size_t index,
                            cnor_fs_ext2_dirent_t *result)
{
    lh_uint64_t offset = 0;
    lh_size_t position = 0;
    if (!reader || !super || !directory || !result)
    {
        return LH_FALSE;
    }
    while (cnor_fs_ext2_directory_next(reader, super, directory, &offset, result))
    {
        if (position == index)
        {
            return LH_TRUE;
        }
        ++position;
    }
    return LH_FALSE;
}

lh_bool_t
cnor_fs_ext2_directory_find(const cnor_fs_ext2_reader_t *reader, const cnor_fs_ext2_super_t *super,
                            const cnor_fs_ext2_inode_t *directory, const char *name,
                            lh_size_t length, cnor_fs_ext2_dirent_t *result)
{
    lh_uint64_t offset = 0;
    cnor_fs_ext2_dirent_t entry;
    if (!reader || !super || !directory || !name || !length || !result)
    {
        return LH_FALSE;
    }
    while (cnor_fs_ext2_directory_next(reader, super, directory, &offset, &entry))
    {
        if (entry.name_length != length)
        {
            continue;
        }
        lh_size_t index = 0;
        while (index < length && entry.name[index] == name[index])
        {
            ++index;
        }
        if (index == length)
        {
            *result = entry;
            return LH_TRUE;
        }
    }
    return LH_FALSE;
}
