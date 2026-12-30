/**
 * @file
 * @brief Read-only ext2 lookup, listing and file access.
 */
#include "adapters/storage/ext2/ext2.h"
#include "adapters/storage/ext2/directory.h"
#include "adapters/storage/ext2/format.h"
#include "adapters/storage/ext2/inode.h"
#include "cnor/text/utf8.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_ext2_slot_t *
cnor_ext2_open_slot(cnor_ext2_t *volume, cnor_uint32_t cookie)
{
    return volume && cookie && cookie <= volume->count && volume->slots[cookie - 1u].open
               ? &volume->slots[cookie - 1u]
               : CNOR_NULL;
}

/**
 * @brief Resolve a relative path to the object it names.
 * @param[in] volume Live volume.
 * @param[in] path Canonical relative path; an empty path names the root.
 * @param[out] inode Writable inode number, unchanged on failure.
 * @param[out] directory Whether the object is a directory.
 * @return true when the path exists and names a regular file or a directory.
 */
static cnor_bool_t
resolve(cnor_ext2_t *volume, const char *path, cnor_uint32_t *inode, cnor_bool_t *directory)
{
    cnor_uint32_t current = CNOR_EXT2_ROOT_INODE;
    const char *cursor = path;
    if (!volume || !path || !inode || !directory)
    {
        return CNOR_FALSE;
    }
    for (;;)
    {
        cnor_ext2_inode_t parent;
        cnor_bool_t parent_directory;
        if (!cnor_ext2_inode_read(&volume->reader, &volume->super, current, &parent) ||
            !cnor_ext2_inode_kind(&parent, &parent_directory) || !parent_directory)
        {
            return CNOR_FALSE;
        }
        const char *slash = cursor;
        while (*slash && *slash != '/')
        {
            ++slash;
        }
        cnor_size_t length = (cnor_size_t)(slash - cursor);
        if (!length)
        {
            /* The root of the filesystem. */
            *inode = current;
            *directory = CNOR_TRUE;
            return CNOR_TRUE;
        }
        cnor_ext2_dirent_t entry;
        if (!cnor_ext2_directory_find(&volume->reader, &volume->super, &parent, cursor, length,
                                      &entry))
        {
            return CNOR_FALSE;
        }
        if (!*slash)
        {
            cnor_ext2_inode_t found;
            if (!cnor_ext2_inode_read(&volume->reader, &volume->super, entry.inode, &found) ||
                !cnor_ext2_inode_kind(&found, directory))
            {
                return CNOR_FALSE;
            }
            *inode = entry.inode;
            return CNOR_TRUE;
        }
        current = entry.inode;
        cursor = slash + 1;
    }
}

/**
 * @brief Open an existing regular file by canonical relative names.
 * @param[in,out] context Live volume.
 * @param[in] path Canonical relative pathname.
 * @param[in] mode Requested access, limited to reading.
 * @param[out] file Writable native cookie.
 * @return true only after a successful lookup of a regular file.
 */
static cnor_bool_t
open_file(void *context, const char *path, cnor_fs_mode_t mode, cnor_uint32_t *file)
{
    cnor_ext2_t *volume = context;
    if (!volume || !file || mode != CNOR_FS_READ)
    {
        return CNOR_FALSE;
    }
    cnor_size_t index = 0;
    while (index < volume->count && volume->slots[index].open)
    {
        ++index;
    }
    if (index == volume->count)
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t inode;
    cnor_bool_t directory;
    if (!resolve(volume, path, &inode, &directory) || directory)
    {
        return CNOR_FALSE;
    }
    cnor_ext2_inode_t node;
    if (!cnor_ext2_inode_read(&volume->reader, &volume->super, inode, &node))
    {
        return CNOR_FALSE;
    }
    volume->slots[index].inode = inode;
    volume->slots[index].size = node.size;
    volume->slots[index].open = CNOR_TRUE;
    *file = (cnor_uint32_t)(index + 1u);
    return CNOR_TRUE;
}

/**
 * @brief Read file bytes across block boundaries, clipping at EOF.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @param[in] offset Byte offset.
 * @param[out] data Writable output, disjoint from media and scratch.
 * @param[in] size Maximum requested bytes.
 * @param[out] actual Number transferred on success.
 * @return true on successful read or EOF; partial data possible on I/O failure.
 */
static cnor_bool_t
read_file(void *context, cnor_uint32_t file, cnor_uint64_t offset, cnor_uint8_t *data,
          cnor_size_t size, cnor_size_t *actual)
{
    cnor_ext2_t *volume = context;
    cnor_ext2_slot_t *slot = cnor_ext2_open_slot(volume, file);
    cnor_ext2_inode_t inode;
    if (!slot || !actual || (!data && size))
    {
        return CNOR_FALSE;
    }
    if (offset >= slot->size)
    {
        *actual = 0;
        return CNOR_TRUE;
    }
    cnor_size_t take = (slot->size - offset) < size ? (cnor_size_t)(slot->size - offset) : size;
    if (!cnor_ext2_inode_read(&volume->reader, &volume->super, slot->inode, &inode))
    {
        return CNOR_FALSE;
    }
    cnor_size_t done = 0;
    while (done < take)
    {
        cnor_uint64_t position = offset + done;
        cnor_uint64_t logical = position / volume->super.block_bytes;
        cnor_uint32_t within = (cnor_uint32_t)(position % volume->super.block_bytes);
        cnor_uint32_t physical;
        if (logical > CNOR_UINT32_MAX ||
            !cnor_ext2_inode_map(&volume->reader, &volume->super, &inode, (cnor_uint32_t)logical,
                                 &physical))
        {
            return CNOR_FALSE;
        }
        cnor_size_t chunk = volume->super.block_bytes - within;
        if (chunk > take - done)
        {
            chunk = take - done;
        }
        if (physical)
        {
            if (!cnor_ext2_read(&volume->reader,
                                (cnor_uint64_t)physical * volume->super.block_bytes + within,
                                data + done, chunk))
            {
                return CNOR_FALSE;
            }
        }
        else
        {
            /* A hole in the object reads as zero bytes. */
            for (cnor_size_t i = 0; i < chunk; ++i)
            {
                data[done + i] = 0;
            }
        }
        done += chunk;
    }
    *actual = done;
    return CNOR_TRUE;
}

/**
 * @brief Query the open file's directory length.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @param[out] size Current length in bytes.
 * @return true for a live cookie.
 */
static cnor_bool_t
file_size(void *context, cnor_uint32_t file, cnor_uint64_t *size)
{
    cnor_ext2_slot_t *slot = cnor_ext2_open_slot(context, file);
    if (!slot || !size)
    {
        return CNOR_FALSE;
    }
    *size = slot->size;
    return CNOR_TRUE;
}

/**
 * @brief Release a live native open-file slot.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @return true if a slot was released.
 */
static cnor_bool_t
close_file(void *context, cnor_uint32_t file)
{
    cnor_ext2_slot_t *slot = cnor_ext2_open_slot(context, file);
    if (!slot)
    {
        return CNOR_FALSE;
    }
    slot->open = CNOR_FALSE;
    return CNOR_TRUE;
}

/**
 * @brief Report the metadata of one path without opening it.
 * @param[in,out] context Live volume.
 * @param[in] path Canonical relative path; an empty path names the root.
 * @param[out] metadata Writable metadata, unchanged on failure.
 * @return true when the path exists and its metadata was reported.
 */
static cnor_bool_t
stat_path(void *context, const char *path, cnor_fs_metadata_t *metadata)
{
    cnor_ext2_t *volume = context;
    cnor_uint32_t inode;
    cnor_bool_t directory;
    if (!volume || !metadata || !path)
    {
        return CNOR_FALSE;
    }
    if (!resolve(volume, path, &inode, &directory))
    {
        return CNOR_FALSE;
    }
    if (directory)
    {
        metadata->kind = CNOR_FS_KIND_DIRECTORY;
        metadata->size = 0;
        return CNOR_TRUE;
    }
    cnor_ext2_inode_t node;
    if (!cnor_ext2_inode_read(&volume->reader, &volume->super, inode, &node))
    {
        return CNOR_FALSE;
    }
    metadata->kind = CNOR_FS_KIND_FILE;
    metadata->size = node.size;
    return CNOR_TRUE;
}

/**
 * @brief Check that a name is a valid UTF-8 byte sequence.
 * @param[in] name Name bytes.
 * @param[in] length Length of the name in bytes.
 * @return true for a valid sequence.
 */
static cnor_bool_t
valid_name(const char *name, cnor_size_t length)
{
    cnor_size_t offset = 0;
    while (offset < length)
    {
        cnor_uint32_t scalar;
        cnor_size_t used =
            cnor_text_utf8_decode((const cnor_uint8_t *)name + offset, length - offset, &scalar);
        if (!used)
        {
            return CNOR_FALSE;
        }
        offset += used;
    }
    return CNOR_TRUE;
}

/**
 * @brief Report one entry of a directory by its position.
 * @param[in,out] context Live volume.
 * @param[in] path Canonical relative path of a directory; empty names the root.
 * @param[in] index Zero-based position of the entry within the directory.
 * @param[out] entry Writable entry, unchanged on failure.
 * @return true when the entry exists and was reported.
 */
static cnor_bool_t
readdir_path(void *context, const char *path, cnor_size_t index, cnor_fs_entry_t *entry)
{
    cnor_ext2_t *volume = context;
    cnor_uint32_t inode;
    cnor_bool_t directory;
    if (!volume || !entry || !path)
    {
        return CNOR_FALSE;
    }
    if (!resolve(volume, path, &inode, &directory) || !directory)
    {
        return CNOR_FALSE;
    }
    cnor_ext2_inode_t node;
    if (!cnor_ext2_inode_read(&volume->reader, &volume->super, inode, &node))
    {
        return CNOR_FALSE;
    }
    cnor_ext2_dirent_t found;
    if (!cnor_ext2_directory_read(&volume->reader, &volume->super, &node, index, &found))
    {
        return CNOR_FALSE;
    }
    if (!valid_name(found.name, found.name_length) ||
        found.name_length + 1u > CNOR_FS_NAME_BYTES)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < found.name_length; ++i)
    {
        entry->name[i] = found.name[i];
    }
    entry->name[found.name_length] = '\0';
    entry->length = found.name_length;
    cnor_ext2_inode_t child;
    cnor_bool_t child_directory;
    if (!cnor_ext2_inode_read(&volume->reader, &volume->super, found.inode, &child) ||
        !cnor_ext2_inode_kind(&child, &child_directory))
    {
        return CNOR_FALSE;
    }
    if (child_directory)
    {
        entry->metadata.kind = CNOR_FS_KIND_DIRECTORY;
        entry->metadata.size = 0;
    }
    else
    {
        entry->metadata.kind = CNOR_FS_KIND_FILE;
        entry->metadata.size = child.size;
    }
    return CNOR_TRUE;
}

cnor_bool_t
cnor_ext2_init(cnor_ext2_t *volume, const cnor_block_t *block, cnor_uint64_t base,
               cnor_uint64_t length, cnor_ext2_slot_t *slots, cnor_size_t count,
               cnor_uint8_t *scratch, cnor_size_t scratch_size)
{
    cnor_uint64_t capacity;
    if (!volume || !block || !slots || !count || count > CNOR_UINT32_MAX ||
        count > CNOR_SIZE_MAX / sizeof(*slots) || !scratch ||
        scratch_size < block->geometry.bytes ||
        !cnor_block_capacity(block, &capacity) || base > capacity || length > capacity - base ||
        length < CNOR_EXT2_SUPER_OFFSET + CNOR_EXT2_SUPER_BYTES)
    {
        return CNOR_FALSE;
    }
    volume->block = block;
    volume->base = base;
    volume->length = length;
    volume->scratch = scratch;
    volume->scratch_size = scratch_size;
    volume->reader.block = block;
    volume->reader.base = base;
    volume->reader.length = length;
    volume->reader.scratch = scratch;
    volume->reader.scratch_size = scratch_size;
    cnor_uint8_t super[CNOR_EXT2_SUPER_BYTES];
    if (!cnor_ext2_read(&volume->reader, CNOR_EXT2_SUPER_OFFSET, super, sizeof(super)) ||
        !cnor_ext2_super_parse(super, &volume->super))
    {
        return CNOR_FALSE;
    }
    if ((cnor_uint64_t)volume->super.blocks_count * volume->super.block_bytes > length)
    {
        return CNOR_FALSE;
    }
    cnor_ext2_inode_t root;
    cnor_bool_t directory;
    if (!cnor_ext2_inode_read(&volume->reader, &volume->super, CNOR_EXT2_ROOT_INODE, &root) ||
        !cnor_ext2_inode_kind(&root, &directory) || !directory)
    {
        return CNOR_FALSE;
    }
    volume->slots = slots;
    volume->count = count;
    for (cnor_size_t i = 0; i < count; ++i)
    {
        slots[i].open = CNOR_FALSE;
        slots[i].inode = 0;
        slots[i].size = 0;
    }
    volume->fs.open = open_file;
    volume->fs.read = read_file;
    volume->fs.write = CNOR_NULL;
    volume->fs.size = file_size;
    volume->fs.close = close_file;
    volume->fs.stat = stat_path;
    volume->fs.readdir = readdir_path;
    volume->fs.context = volume;
    return CNOR_TRUE;
}
