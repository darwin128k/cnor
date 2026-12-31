/**
 * @file
 * @brief Read-only ext2 lookup, listing and file access.
 */
#include "cnor/fs/ext2.h"
#include "cnor/fs/ext2/directory.h"
#include "cnor/fs/ext2/format.h"
#include "cnor/fs/ext2/inode.h"
#include "lh/text/utf8.h"
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include "lh/bool.h"
#include "lh/null.h"

cnor_fs_ext2_slot_t *
cnor_fs_ext2_open_slot(cnor_fs_ext2_t *volume, lh_uint32_t cookie)
{
    return volume && cookie && cookie <= volume->count && volume->slots[cookie - 1u].open
               ? &volume->slots[cookie - 1u]
               : LH_NULL;
}

/**
 * @brief Resolve a relative path to the object it names.
 * @param[in] volume Live volume.
 * @param[in] path Canonical relative path; an empty path names the root.
 * @param[out] inode Writable inode number, unchanged on failure.
 * @param[out] directory Whether the object is a directory.
 * @return true when the path exists and names a regular file or a directory.
 */
static lh_bool_t
resolve(cnor_fs_ext2_t *volume, const char *path, lh_uint32_t *inode, lh_bool_t *directory)
{
    lh_uint32_t current = CNOR_FS_EXT2_ROOT_INODE;
    const char *cursor = path;
    if (!volume || !path || !inode || !directory)
    {
        return LH_FALSE;
    }
    for (;;)
    {
        cnor_fs_ext2_inode_t parent;
        lh_bool_t parent_directory;
        if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, current, &parent) ||
            !cnor_fs_ext2_inode_kind(&parent, &parent_directory) || !parent_directory)
        {
            return LH_FALSE;
        }
        const char *slash = cursor;
        while (*slash && *slash != '/')
        {
            ++slash;
        }
        lh_size_t length = (lh_size_t)(slash - cursor);
        if (!length)
        {
            /* The root of the filesystem. */
            *inode = current;
            *directory = LH_TRUE;
            return LH_TRUE;
        }
        cnor_fs_ext2_dirent_t entry;
        if (!cnor_fs_ext2_directory_find(&volume->reader, &volume->super, &parent, cursor, length,
                                         &entry))
        {
            return LH_FALSE;
        }
        if (!*slash)
        {
            cnor_fs_ext2_inode_t found;
            if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, entry.inode, &found) ||
                !cnor_fs_ext2_inode_kind(&found, directory))
            {
                return LH_FALSE;
            }
            *inode = entry.inode;
            return LH_TRUE;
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
static lh_bool_t
open_file(void *context, const char *path, cnor_fs_mode_t mode, lh_uint32_t *file)
{
    cnor_fs_ext2_t *volume = context;
    if (!volume || !file || mode != CNOR_FS_READ)
    {
        return LH_FALSE;
    }
    lh_size_t index = 0;
    while (index < volume->count && volume->slots[index].open)
    {
        ++index;
    }
    if (index == volume->count)
    {
        return LH_FALSE;
    }
    lh_uint32_t inode;
    lh_bool_t directory;
    if (!resolve(volume, path, &inode, &directory) || directory)
    {
        return LH_FALSE;
    }
    cnor_fs_ext2_inode_t node;
    if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, inode, &node))
    {
        return LH_FALSE;
    }
    volume->slots[index].inode = inode;
    volume->slots[index].size = node.size;
    volume->slots[index].open = LH_TRUE;
    *file = (lh_uint32_t)(index + 1u);
    return LH_TRUE;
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
static lh_bool_t
read_file(void *context, lh_uint32_t file, lh_uint64_t offset, lh_uint8_t *data, lh_size_t size,
          lh_size_t *actual)
{
    cnor_fs_ext2_t *volume = context;
    cnor_fs_ext2_slot_t *slot = cnor_fs_ext2_open_slot(volume, file);
    cnor_fs_ext2_inode_t inode;
    if (!slot || !actual || (!data && size))
    {
        return LH_FALSE;
    }
    if (offset >= slot->size)
    {
        *actual = 0;
        return LH_TRUE;
    }
    lh_size_t take = (slot->size - offset) < size ? (lh_size_t)(slot->size - offset) : size;
    if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, slot->inode, &inode))
    {
        return LH_FALSE;
    }
    lh_size_t done = 0;
    while (done < take)
    {
        lh_uint64_t position = offset + done;
        lh_uint64_t logical = position / volume->super.block_bytes;
        lh_uint32_t within = (lh_uint32_t)(position % volume->super.block_bytes);
        lh_uint32_t physical;
        if (logical > LH_UINT32_MAX ||
            !cnor_fs_ext2_inode_map(&volume->reader, &volume->super, &inode, (lh_uint32_t)logical,
                                    &physical))
        {
            return LH_FALSE;
        }
        lh_size_t chunk = volume->super.block_bytes - within;
        if (chunk > take - done)
        {
            chunk = take - done;
        }
        if (physical)
        {
            if (!cnor_fs_ext2_read(&volume->reader,
                                   (lh_uint64_t)physical * volume->super.block_bytes + within,
                                   data + done, chunk))
            {
                return LH_FALSE;
            }
        }
        else
        {
            /* A hole in the object reads as zero bytes. */
            for (lh_size_t i = 0; i < chunk; ++i)
            {
                data[done + i] = 0;
            }
        }
        done += chunk;
    }
    *actual = done;
    return LH_TRUE;
}

/**
 * @brief Query the open file's directory length.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @param[out] size Current length in bytes.
 * @return true for a live cookie.
 */
static lh_bool_t
file_size(void *context, lh_uint32_t file, lh_uint64_t *size)
{
    cnor_fs_ext2_slot_t *slot = cnor_fs_ext2_open_slot(context, file);
    if (!slot || !size)
    {
        return LH_FALSE;
    }
    *size = slot->size;
    return LH_TRUE;
}

/**
 * @brief Release a live native open-file slot.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @return true if a slot was released.
 */
static lh_bool_t
close_file(void *context, lh_uint32_t file)
{
    cnor_fs_ext2_slot_t *slot = cnor_fs_ext2_open_slot(context, file);
    if (!slot)
    {
        return LH_FALSE;
    }
    slot->open = LH_FALSE;
    return LH_TRUE;
}

/**
 * @brief Report the metadata of one path without opening it.
 * @param[in,out] context Live volume.
 * @param[in] path Canonical relative path; an empty path names the root.
 * @param[out] metadata Writable metadata, unchanged on failure.
 * @return true when the path exists and its metadata was reported.
 */
static lh_bool_t
stat_path(void *context, const char *path, cnor_fs_metadata_t *metadata)
{
    cnor_fs_ext2_t *volume = context;
    lh_uint32_t inode;
    lh_bool_t directory;
    if (!volume || !metadata || !path)
    {
        return LH_FALSE;
    }
    if (!resolve(volume, path, &inode, &directory))
    {
        return LH_FALSE;
    }
    if (directory)
    {
        metadata->kind = CNOR_FS_KIND_DIRECTORY;
        metadata->size = 0;
        return LH_TRUE;
    }
    cnor_fs_ext2_inode_t node;
    if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, inode, &node))
    {
        return LH_FALSE;
    }
    metadata->kind = CNOR_FS_KIND_FILE;
    metadata->size = node.size;
    return LH_TRUE;
}

/**
 * @brief Check that a name is a valid UTF-8 byte sequence.
 * @param[in] name Name bytes.
 * @param[in] length Length of the name in bytes.
 * @return true for a valid sequence.
 */
static lh_bool_t
valid_name(const char *name, lh_size_t length)
{
    lh_size_t offset = 0;
    while (offset < length)
    {
        lh_uint32_t scalar;
        lh_size_t used =
            lh_text_utf8_decode((const lh_uint8_t *)name + offset, length - offset, &scalar);
        if (!used)
        {
            return LH_FALSE;
        }
        offset += used;
    }
    return LH_TRUE;
}

/**
 * @brief Report one entry of a directory by its position.
 * @param[in,out] context Live volume.
 * @param[in] path Canonical relative path of a directory; empty names the root.
 * @param[in] index Zero-based position of the entry within the directory.
 * @param[out] entry Writable entry, unchanged on failure.
 * @return true when the entry exists and was reported.
 */
static lh_bool_t
readdir_path(void *context, const char *path, lh_size_t index, cnor_fs_entry_t *entry)
{
    cnor_fs_ext2_t *volume = context;
    lh_uint32_t inode;
    lh_bool_t directory;
    if (!volume || !entry || !path)
    {
        return LH_FALSE;
    }
    if (!resolve(volume, path, &inode, &directory) || !directory)
    {
        return LH_FALSE;
    }
    cnor_fs_ext2_inode_t node;
    if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, inode, &node))
    {
        return LH_FALSE;
    }
    cnor_fs_ext2_dirent_t found;
    if (!cnor_fs_ext2_directory_read(&volume->reader, &volume->super, &node, index, &found))
    {
        return LH_FALSE;
    }
    if (!valid_name(found.name, found.name_length) || found.name_length + 1u > CNOR_FS_NAME_BYTES)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < found.name_length; ++i)
    {
        entry->name[i] = found.name[i];
    }
    entry->name[found.name_length] = '\0';
    entry->length = found.name_length;
    cnor_fs_ext2_inode_t child;
    lh_bool_t child_directory;
    if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, found.inode, &child) ||
        !cnor_fs_ext2_inode_kind(&child, &child_directory))
    {
        return LH_FALSE;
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
    return LH_TRUE;
}

lh_bool_t
cnor_fs_ext2_init(cnor_fs_ext2_t *volume, const cnor_fs_block_t *block, lh_uint64_t base,
                  lh_uint64_t length, cnor_fs_ext2_slot_t *slots, lh_size_t count,
                  lh_uint8_t *scratch, lh_size_t scratch_size)
{
    lh_uint64_t capacity;
    if (!volume || !block || !slots || !count || count > LH_UINT32_MAX ||
        count > LH_SIZE_MAX / sizeof(*slots) || !scratch || scratch_size < block->geometry.bytes ||
        !cnor_fs_block_capacity(block, &capacity) || base > capacity || length > capacity - base ||
        length < CNOR_FS_EXT2_SUPER_OFFSET + CNOR_FS_EXT2_SUPER_BYTES)
    {
        return LH_FALSE;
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
    lh_uint8_t super[CNOR_FS_EXT2_SUPER_BYTES];
    if (!cnor_fs_ext2_read(&volume->reader, CNOR_FS_EXT2_SUPER_OFFSET, super, sizeof(super)) ||
        !cnor_fs_ext2_super_parse(super, &volume->super))
    {
        return LH_FALSE;
    }
    if ((lh_uint64_t)volume->super.blocks_count * volume->super.block_bytes > length)
    {
        return LH_FALSE;
    }
    cnor_fs_ext2_inode_t root;
    lh_bool_t directory;
    if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, CNOR_FS_EXT2_ROOT_INODE, &root) ||
        !cnor_fs_ext2_inode_kind(&root, &directory) || !directory)
    {
        return LH_FALSE;
    }
    volume->slots = slots;
    volume->count = count;
    for (lh_size_t i = 0; i < count; ++i)
    {
        slots[i].open = LH_FALSE;
        slots[i].inode = 0;
        slots[i].size = 0;
    }
    volume->fs.open = open_file;
    volume->fs.read = read_file;
    volume->fs.write = LH_NULL;
    volume->fs.size = file_size;
    volume->fs.close = close_file;
    volume->fs.stat = stat_path;
    volume->fs.readdir = readdir_path;
    volume->fs.context = volume;
    return LH_TRUE;
}
