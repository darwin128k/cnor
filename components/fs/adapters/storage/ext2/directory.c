/**
 * @file
 * @brief Linear directory entries of an ext2 filesystem.
 */
#include "adapters/storage/ext2/directory.h"
#include "adapters/storage/ext2/format.h"
#include "cnor/binary.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_ext2_directory_next(const cnor_ext2_reader_t *reader, const cnor_ext2_super_t *super,
                         const cnor_ext2_inode_t *directory, cnor_uint64_t *offset,
                         cnor_ext2_dirent_t *result)
{
    if (!reader || !super || !directory || !offset || !result)
    {
        return CNOR_FALSE;
    }
    while (*offset < directory->size)
    {
        cnor_uint32_t logical = (cnor_uint32_t)(*offset / super->block_bytes);
        cnor_uint32_t within = (cnor_uint32_t)(*offset % super->block_bytes);
        cnor_uint32_t physical;
        if (!cnor_ext2_inode_map(reader, super, directory, logical, &physical) || !physical)
        {
            return CNOR_FALSE;
        }
        if (within + CNOR_EXT2_DIR_HEADER_BYTES > super->block_bytes)
        {
            return CNOR_FALSE;
        }
        cnor_uint64_t address = (cnor_uint64_t)physical * super->block_bytes + within;
        cnor_uint8_t header[CNOR_EXT2_DIR_HEADER_BYTES];
        if (!cnor_ext2_read(reader, address, header, sizeof(header)))
        {
            return CNOR_FALSE;
        }
        cnor_uint32_t inode = cnor_binary_read_le32(header + CNOR_EXT2_DIR_INODE);
        cnor_uint16_t record = cnor_binary_read_le16(header + CNOR_EXT2_DIR_RECORD_LENGTH);
        cnor_uint8_t name_length = header[CNOR_EXT2_DIR_NAME_LENGTH];
        cnor_uint8_t file_type = header[CNOR_EXT2_DIR_FILE_TYPE];
        if (record < CNOR_EXT2_DIR_RECORD_MIN || (record & 3u) ||
            within + record > super->block_bytes || !name_length ||
            name_length > record - CNOR_EXT2_DIR_HEADER_BYTES)
        {
            return CNOR_FALSE;
        }
        char name[CNOR_EXT2_NAME_MAX];
        if (!cnor_ext2_read(reader, address + CNOR_EXT2_DIR_NAME, (cnor_uint8_t *)name,
                            name_length))
        {
            return CNOR_FALSE;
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
        for (cnor_size_t i = 0; i < name_length; ++i)
        {
            result->name[i] = name[i];
        }
        return CNOR_TRUE;
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_ext2_directory_read(const cnor_ext2_reader_t *reader, const cnor_ext2_super_t *super,
                         const cnor_ext2_inode_t *directory, cnor_size_t index,
                         cnor_ext2_dirent_t *result)
{
    cnor_uint64_t offset = 0;
    cnor_size_t position = 0;
    if (!reader || !super || !directory || !result)
    {
        return CNOR_FALSE;
    }
    while (cnor_ext2_directory_next(reader, super, directory, &offset, result))
    {
        if (position == index)
        {
            return CNOR_TRUE;
        }
        ++position;
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_ext2_directory_find(const cnor_ext2_reader_t *reader, const cnor_ext2_super_t *super,
                         const cnor_ext2_inode_t *directory, const char *name, cnor_size_t length,
                         cnor_ext2_dirent_t *result)
{
    cnor_uint64_t offset = 0;
    cnor_ext2_dirent_t entry;
    if (!reader || !super || !directory || !name || !length || !result)
    {
        return CNOR_FALSE;
    }
    while (cnor_ext2_directory_next(reader, super, directory, &offset, &entry))
    {
        if (entry.name_length != length)
        {
            continue;
        }
        cnor_size_t index = 0;
        while (index < length && entry.name[index] == name[index])
        {
            ++index;
        }
        if (index == length)
        {
            *result = entry;
            return CNOR_TRUE;
        }
    }
    return CNOR_FALSE;
}
