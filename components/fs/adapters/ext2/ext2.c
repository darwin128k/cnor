/**
 * @file
 * @brief Read-only ext2 lookup, listing and file access.
 */
#include "cnor/fs/ext2.h"
#include "cnor/fs/clock/seconds.h"
#include "cnor/fs/ext2/directory.h"
#include "cnor/fs/ext2/format.h"
#include "cnor/fs/ext2/inode.h"
#include "lh/core/str/utf8.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/util/addr.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

cnor_fs_ext2_slot_t *
cnor_fs_ext2_open_slot(cnor_fs_ext2_t *volume, lh_u32_t cookie)
{
    return volume && cookie && cookie <= volume->count && volume->slots[cookie - 1u].open
               ? &volume->slots[cookie - 1u]
               : lh_null;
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
resolve(cnor_fs_ext2_t *volume, const char *path, lh_u32_t *inode, lh_bool_t *directory)
{
    lh_u32_t current = CNOR_FS_EXT2_ROOT_INODE;
    const char *cursor = path;
    if (!volume || !path || !inode || !directory)
    {
        return lh_bool_false;
    }
    for (;;)
    {
        cnor_fs_ext2_inode_t parent;
        lh_bool_t parent_directory;
        if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, current, &parent) ||
            !cnor_fs_ext2_inode_kind(&parent, &parent_directory) || !parent_directory)
        {
            return lh_bool_false;
        }
        const char *slash = cursor;
        while (*slash && *slash != '/')
        {
            ++slash;
        }
        lh_usize_t length = (lh_usize_t)(slash - cursor);
        if (!length)
        {
            /* The root of the filesystem. */
            *inode = current;
            *directory = lh_bool_true;
            return lh_bool_true;
        }
        cnor_fs_ext2_dirent_t entry;
        if (!cnor_fs_ext2_directory_find(&volume->reader, &volume->super, &parent, cursor, length,
                                         &entry))
        {
            return lh_bool_false;
        }
        if (!*slash)
        {
            cnor_fs_ext2_inode_t found;
            if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, entry.inode, &found) ||
                !cnor_fs_ext2_inode_kind(&found, directory))
            {
                return lh_bool_false;
            }
            *inode = entry.inode;
            return lh_bool_true;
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
open_file(void *context, const char *path, cnor_fs_mode_t mode, lh_u32_t *file)
{
    cnor_fs_ext2_t *volume = context;
    if (!volume || !file || mode != CNOR_FS_READ)
    {
        return lh_bool_false;
    }
    lh_usize_t index = 0;
    while (index < volume->count && volume->slots[index].open)
    {
        ++index;
    }
    if (index == volume->count)
    {
        return lh_bool_false;
    }
    lh_u32_t inode;
    lh_bool_t directory;
    if (!resolve(volume, path, &inode, &directory) || directory)
    {
        return lh_bool_false;
    }
    cnor_fs_ext2_inode_t node;
    if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, inode, &node))
    {
        return lh_bool_false;
    }
    volume->slots[index].inode = inode;
    volume->slots[index].size = node.size;
    volume->slots[index].open = lh_bool_true;
    *file = (lh_u32_t)(index + 1u);
    return lh_bool_true;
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
read_file(void *context, lh_u32_t file, lh_u64_t offset, lh_u8_t *data, lh_usize_t size,
          lh_usize_t *actual)
{
    cnor_fs_ext2_t *volume = context;
    cnor_fs_ext2_slot_t *slot = cnor_fs_ext2_open_slot(volume, file);
    cnor_fs_ext2_inode_t inode;
    if (!slot || !actual || (!data && size))
    {
        return lh_bool_false;
    }
    if (offset >= slot->size)
    {
        *actual = 0;
        return lh_bool_true;
    }
    lh_usize_t take = (slot->size - offset) < size ? (lh_usize_t)(slot->size - offset) : size;
    if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, slot->inode, &inode))
    {
        return lh_bool_false;
    }
    lh_usize_t done = 0;
    while (done < take)
    {
        lh_u64_t position = offset + done;
        lh_u64_t logical = position >> volume->super.block_shift;
        lh_u32_t within = (lh_u32_t)lh_addr_align_by_offset(position, volume->super.block_bytes);
        lh_u32_t physical;
        if (logical > LH_U32_T_MAX || !cnor_fs_ext2_inode_map(&volume->reader, &volume->super,
                                                              &inode, (lh_u32_t)logical, &physical))
        {
            return lh_bool_false;
        }
        lh_usize_t chunk = volume->super.block_bytes - within;
        if (chunk > take - done)
        {
            chunk = take - done;
        }
        if (physical)
        {
            if (!cnor_fs_ext2_read(&volume->reader,
                                   (lh_u64_t)physical * volume->super.block_bytes + within,
                                   data + done, chunk))
            {
                return lh_bool_false;
            }
        }
        else
        {
            /* A hole in the object reads as zero bytes. */
            for (lh_usize_t i = 0; i < chunk; ++i)
            {
                data[done + i] = 0;
            }
        }
        done += chunk;
    }
    *actual = done;
    return lh_bool_true;
}

/**
 * @brief Query the open file's directory length.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @param[out] size Current length in bytes.
 * @return true for a live cookie.
 */
static lh_bool_t
file_size(void *context, lh_u32_t file, lh_u64_t *size)
{
    cnor_fs_ext2_slot_t *slot = cnor_fs_ext2_open_slot(context, file);
    if (!slot || !size)
    {
        return lh_bool_false;
    }
    *size = slot->size;
    return lh_bool_true;
}

/**
 * @brief Release a live native open-file slot.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @return true if a slot was released.
 */
static lh_bool_t
close_file(void *context, lh_u32_t file)
{
    cnor_fs_ext2_slot_t *slot = cnor_fs_ext2_open_slot(context, file);
    if (!slot)
    {
        return lh_bool_false;
    }
    slot->open = lh_bool_false;
    return lh_bool_true;
}

/**
 * @brief Describe the object of one inode.
 * @param[in] inode Checked inode.
 * @param[in] directory Whether the object is a directory.
 * @param[out] metadata Writable metadata, completely overwritten.
 */
static void
describe(const cnor_fs_ext2_inode_t *inode, lh_bool_t directory, cnor_fs_metadata_t *metadata)
{
    cnor_fs_metadata_set(metadata, directory ? CNOR_FS_KIND_DIRECTORY : CNOR_FS_KIND_FILE,
                         directory ? 0 : inode->size);
    if (inode->written)
    {
        /* An inode holds no other values than this conversion accepts. */
        (void)cnor_fs_clock_seconds(inode->written, &metadata->written);
    }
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
    lh_u32_t inode;
    lh_bool_t directory;
    if (!volume || !metadata || !path)
    {
        return lh_bool_false;
    }
    if (!resolve(volume, path, &inode, &directory))
    {
        return lh_bool_false;
    }
    cnor_fs_ext2_inode_t node;
    if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, inode, &node))
    {
        return lh_bool_false;
    }
    describe(&node, directory, metadata);
    return lh_bool_true;
}

/**
 * @brief Check that a name is a valid UTF-8 byte sequence.
 * @param[in] name Name bytes.
 * @param[in] length Length of the name in bytes.
 * @return true for a valid sequence.
 */
static lh_bool_t
valid_name(const char *name, lh_usize_t length)
{
    lh_usize_t offset = 0;
    while (offset < length)
    {
        lh_u32_t scalar;
        lh_u32_t used;
        if (!lh_str_utf8_try_decode(name, length, offset, &scalar, &used))
        {
            return lh_bool_false;
        }
        offset += used;
    }
    return lh_bool_true;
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
readdir_path(void *context, const char *path, lh_usize_t index, cnor_fs_entry_t *entry)
{
    cnor_fs_ext2_t *volume = context;
    lh_u32_t inode;
    lh_bool_t directory;
    if (!volume || !entry || !path)
    {
        return lh_bool_false;
    }
    if (!resolve(volume, path, &inode, &directory) || !directory)
    {
        return lh_bool_false;
    }
    cnor_fs_ext2_inode_t node;
    if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, inode, &node))
    {
        return lh_bool_false;
    }
    cnor_fs_ext2_dirent_t found;
    if (!cnor_fs_ext2_directory_read(&volume->reader, &volume->super, &node, index, &found))
    {
        return lh_bool_false;
    }
    if (!valid_name(found.name, found.name_length) || found.name_length + 1u > CNOR_FS_NAME_BYTES)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < found.name_length; ++i)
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
        return lh_bool_false;
    }
    describe(&child, child_directory, &entry->metadata);
    return lh_bool_true;
}

lh_bool_t
cnor_fs_ext2_init(cnor_fs_ext2_t *volume, const cnor_fs_block_t *block, lh_u64_t base,
                  lh_u64_t length, cnor_fs_ext2_slot_t *slots, lh_usize_t count, lh_u8_t *scratch,
                  lh_usize_t scratch_size)
{
    lh_u64_t capacity;
    if (!volume || !block || !slots || !count || count > LH_U32_T_MAX ||
        count > LH_USIZE_T_MAX / sizeof(*slots) || !scratch ||
        scratch_size < block->geometry.bytes || !cnor_fs_block_capacity(block, &capacity) ||
        base > capacity || length > capacity - base ||
        length < CNOR_FS_EXT2_SUPER_OFFSET + CNOR_FS_EXT2_SUPER_BYTES)
    {
        return lh_bool_false;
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
    lh_u8_t super[CNOR_FS_EXT2_SUPER_BYTES];
    if (!cnor_fs_ext2_read(&volume->reader, CNOR_FS_EXT2_SUPER_OFFSET, super, sizeof(super)) ||
        !cnor_fs_ext2_super_parse(super, &volume->super))
    {
        return lh_bool_false;
    }
    if ((lh_u64_t)volume->super.blocks_count * volume->super.block_bytes > length)
    {
        return lh_bool_false;
    }
    cnor_fs_ext2_inode_t root;
    lh_bool_t directory;
    if (!cnor_fs_ext2_inode_read(&volume->reader, &volume->super, CNOR_FS_EXT2_ROOT_INODE, &root) ||
        !cnor_fs_ext2_inode_kind(&root, &directory) || !directory)
    {
        return lh_bool_false;
    }
    volume->slots = slots;
    volume->count = count;
    for (lh_usize_t i = 0; i < count; ++i)
    {
        slots[i].open = lh_bool_false;
        slots[i].inode = 0;
        slots[i].size = 0;
    }
    volume->fs.open = open_file;
    volume->fs.read = read_file;
    volume->fs.write = lh_null;
    volume->fs.size = file_size;
    volume->fs.close = close_file;
    volume->fs.stat = stat_path;
    volume->fs.readdir = readdir_path;
    volume->fs.create = lh_null;
    volume->fs.resize = lh_null;
    volume->fs.remove = lh_null;
    volume->fs.mkdir = lh_null;
    volume->fs.rename = lh_null;
    volume->fs.context = volume;
    return lh_bool_true;
}
