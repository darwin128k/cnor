/**
 * @file
 * @brief Fixed pre-provisioned filesystem entries over checked byte-addressable blocks.
 */
#include "cnor/fs/extent.h"
#include "cnor/fs/block/bytes.h"
#include "cnor/fs/path.h"
#include "lh/core/util/str/ptr.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Resolve a native cookie to its file metadata.
 * @param[in,out] volume Live serialized volume.
 * @param[in] cookie Native nonzero entry index.
 * @return Borrowed entry or null when invalid.
 */
static cnor_fs_extent_entry_t *
entry(cnor_fs_extent_t *volume, lh_u32_t cookie)
{
    return cookie && cookie <= volume->count ? &volume->entries[cookie - 1u] : lh_null;
}

/**
 * @brief Open a pre-provisioned file without modifying metadata.
 * @param[in,out] context Live volume.
 * @param[in] path Canonical relative pathname.
 * @param[in] mode Requested access.
 * @param[out] file Writable native cookie.
 * @return true if file exists and requested access is allowed.
 */
static lh_bool_t
open_file(void *context, const char *path, cnor_fs_mode_t mode, lh_u32_t *file)
{
    cnor_fs_extent_t *volume = context;
    if (!path)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < volume->count; ++i)
    {
        if (lh_str_ptr_equals(volume->entries[i].path, path, lh_bool_false))
        {
            if (mode != CNOR_FS_READ && (!volume->entries[i].writable || !volume->block->write))
            {
                return lh_bool_false;
            }
            *file = (lh_u32_t)(i + 1u);
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Read an existing extent, clipping the request at EOF.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @param[in] offset File byte offset.
 * @param[out] data Writable requested buffer.
 * @param[in] size Maximum requested bytes.
 * @param[out] actual Number of bytes read.
 * @return true on successful read or EOF.
 */
static lh_bool_t
read_file(void *context, lh_u32_t file, lh_u64_t offset, lh_u8_t *data, lh_usize_t size,
          lh_usize_t *actual)
{
    cnor_fs_extent_t *volume = context;
    cnor_fs_extent_entry_t *e = entry(volume, file);
    if (!e)
    {
        return lh_bool_false;
    }
    if (offset >= e->size)
    {
        *actual = 0;
        return lh_bool_true;
    }
    lh_u64_t available = e->size - offset;
    lh_usize_t take = available < size ? (lh_usize_t)available : size;
    if (!cnor_fs_block_bytes_read(volume->block, e->offset + offset, data, take, volume->scratch,
                                  volume->scratch_size))
    {
        return lh_bool_false;
    }
    *actual = take;
    return lh_bool_true;
}

/**
 * @brief Write within the reserved extent, extending its length without sparse holes.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @param[in] offset Existing file offset or EOF.
 * @param[in] data Readable source.
 * @param[in] size Requested bytes.
 * @param[out] actual Number of bytes written.
 * @return true after complete transfer and metadata update.
 */
static lh_bool_t
write_file(void *context, lh_u32_t file, lh_u64_t offset, const lh_u8_t *data, lh_usize_t size,
           lh_usize_t *actual)
{
    cnor_fs_extent_t *volume = context;
    cnor_fs_extent_entry_t *e = entry(volume, file);
    if (!e || !e->writable || offset > e->size || size > e->capacity - offset ||
        !cnor_fs_block_bytes_write(volume->block, e->offset + offset, data, size, volume->scratch,
                                   volume->scratch_size))
    {
        return lh_bool_false;
    }
    if (offset + size > e->size)
    {
        e->size = offset + size;
    }
    *actual = size;
    return lh_bool_true;
}

/**
 * @brief Report current file length from volatile metadata.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @param[out] bytes Writable current size.
 * @return true on valid cookie.
 */
static lh_bool_t
file_size(void *context, lh_u32_t file, lh_u64_t *bytes)
{
    cnor_fs_extent_entry_t *e = entry(context, file);
    if (!e)
    {
        return lh_bool_false;
    }
    *bytes = e->size;
    return lh_bool_true;
}

/**
 * @brief A fixed-extent file has no per-open native allocation.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @return true on valid cookie.
 */
static lh_bool_t
close_file(void *context, lh_u32_t file)
{
    return entry(context, file) != lh_null;
}

/**
 * @brief Measure the length of one terminated path.
 * @param[in] text Readable terminated path.
 * @return Number of bytes before the terminator.
 */
static lh_usize_t
text_length(const char *text)
{
    lh_usize_t count = 0;
    while (text[count])
    {
        ++count;
    }
    return count;
}

/**
 * @brief Compare two bounded path components.
 * @param[in] left First component.
 * @param[in] left_length Length of the first component.
 * @param[in] right Second component.
 * @param[in] right_length Length of the second component.
 * @return true for identical components.
 */
static lh_bool_t
same(const char *left, lh_usize_t left_length, const char *right, lh_usize_t right_length)
{
    if (left_length != right_length)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < left_length; ++i)
    {
        if (left[i] != right[i])
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

/**
 * @brief Resolve one entry path against a directory path.
 * @param[in] path Path of the pre-provisioned entry.
 * @param[in] directory Directory path, empty for the volume root.
 * @param[in] directory_length Length of the directory path.
 * @param[out] name First component of the entry below the directory.
 * @param[out] length Length of the resolved component.
 * @param[out] child_directory Whether the component names a directory.
 * @return true when the entry lies directly in the directory.
 */
static lh_bool_t
child_of(const char *path, const char *directory, lh_usize_t directory_length, const char **name,
         lh_usize_t *length, lh_bool_t *child_directory)
{
    if (directory_length)
    {
        for (lh_usize_t i = 0; i < directory_length; ++i)
        {
            if (path[i] != directory[i])
            {
                return lh_bool_false;
            }
        }
        if (path[directory_length] != '/')
        {
            return lh_bool_false;
        }
        path += directory_length + 1u;
    }
    lh_usize_t count = 0;
    while (path[count] && path[count] != '/')
    {
        ++count;
    }
    if (!count)
    {
        return lh_bool_false;
    }
    *name = path;
    *length = count;
    *child_directory = path[count] == '/';
    return lh_bool_true;
}

/**
 * @brief Report whether an earlier entry already names the same child.
 * @param[in] entries Pre-provisioned entries.
 * @param[in] index Index of the current entry.
 * @param[in] directory Directory path, empty for the volume root.
 * @param[in] directory_length Length of the directory path.
 * @param[in] name Component of the current entry.
 * @param[in] length Length of the component.
 * @return true when the component was already reported.
 */
static lh_bool_t
repeated(const cnor_fs_extent_entry_t *entries, lh_usize_t index, const char *directory,
         lh_usize_t directory_length, const char *name, lh_usize_t length)
{
    for (lh_usize_t i = 0; i < index; ++i)
    {
        const char *other;
        lh_usize_t other_length;
        lh_bool_t other_directory;
        if (!child_of(entries[i].path, directory, directory_length, &other, &other_length,
                      &other_directory))
        {
            continue;
        }
        if (same(other, other_length, name, length))
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Report the metadata of one path without opening it.
 * @param[in,out] context Live volume.
 * @param[in] path Canonical relative path; an empty path names the volume root.
 * @param[out] metadata Writable metadata, unchanged on failure.
 * @return true when the path exists and its metadata was reported.
 */
static lh_bool_t
stat_path(void *context, const char *path, cnor_fs_metadata_t *metadata)
{
    cnor_fs_extent_t *volume = context;
    if (!volume || !metadata || !path)
    {
        return lh_bool_false;
    }
    if (!*path)
    {
        metadata->kind = CNOR_FS_KIND_DIRECTORY;
        metadata->size = 0;
        return lh_bool_true;
    }
    for (lh_usize_t i = 0; i < volume->count; ++i)
    {
        const cnor_fs_extent_entry_t *e = &volume->entries[i];
        if (lh_str_ptr_equals(e->path, path, lh_bool_false))
        {
            metadata->kind = CNOR_FS_KIND_FILE;
            metadata->size = e->size;
            return lh_bool_true;
        }
    }
    lh_usize_t directory_length = text_length(path);
    for (lh_usize_t i = 0; i < volume->count; ++i)
    {
        const char *name;
        lh_usize_t length;
        lh_bool_t child_directory;
        if (child_of(volume->entries[i].path, path, directory_length, &name, &length,
                     &child_directory))
        {
            metadata->kind = CNOR_FS_KIND_DIRECTORY;
            metadata->size = 0;
            return lh_bool_true;
        }
    }
    return lh_bool_false;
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
    cnor_fs_extent_t *volume = context;
    lh_usize_t directory_length;
    lh_usize_t position = 0;
    if (!volume || !entry || !path)
    {
        return lh_bool_false;
    }
    directory_length = text_length(path);
    for (lh_usize_t i = 0; i < volume->count; ++i)
    {
        const cnor_fs_extent_entry_t *e = &volume->entries[i];
        const char *name;
        lh_usize_t length;
        lh_bool_t child_directory;
        if (!child_of(e->path, path, directory_length, &name, &length, &child_directory) ||
            repeated(volume->entries, i, path, directory_length, name, length))
        {
            continue;
        }
        if (position < index)
        {
            ++position;
            continue;
        }
        if (length + 1u > CNOR_FS_NAME_BYTES)
        {
            return lh_bool_false;
        }
        for (lh_usize_t k = 0; k < length; ++k)
        {
            entry->name[k] = name[k];
        }
        entry->name[length] = '\0';
        entry->length = length;
        if (child_directory)
        {
            entry->metadata.kind = CNOR_FS_KIND_DIRECTORY;
            entry->metadata.size = 0;
        }
        else
        {
            entry->metadata.kind = CNOR_FS_KIND_FILE;
            entry->metadata.size = e->size;
        }
        return lh_bool_true;
    }
    return lh_bool_false;
}

lh_bool_t
cnor_fs_extent_init(cnor_fs_extent_t *volume, const cnor_fs_block_t *block,
                    cnor_fs_extent_entry_t *entries, lh_usize_t count, lh_u8_t *scratch,
                    lh_usize_t scratch_size)
{
    lh_u64_t capacity;
    if (!volume || !cnor_fs_block_capacity(block, &capacity) || (!entries && count) ||
        count > LH_U32_T_MAX || count > LH_USIZE_T_MAX / sizeof(*entries) || !scratch ||
        scratch_size < block->geometry.bytes)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        const cnor_fs_extent_entry_t *e = &entries[i];
        if (!cnor_fs_path_valid(e->path) || !e->capacity || e->size > e->capacity ||
            e->offset > capacity || e->capacity > capacity - e->offset)
        {
            return lh_bool_false;
        }
        for (lh_usize_t j = 0; j < i; ++j)
        {
            const cnor_fs_extent_entry_t *other = &entries[j];
            if (lh_str_ptr_equals(e->path, other->path, lh_bool_false) ||
                (e->offset < other->offset + other->capacity &&
                 other->offset < e->offset + e->capacity))
            {
                return lh_bool_false;
            }
        }
    }
    volume->block = block;
    volume->entries = entries;
    volume->count = count;
    volume->scratch = scratch;
    volume->scratch_size = scratch_size;
    volume->fs.open = open_file;
    volume->fs.read = read_file;
    volume->fs.write = block->write ? write_file : lh_null;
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
