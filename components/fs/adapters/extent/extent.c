/**
 * @file
 * @brief Fixed pre-provisioned filesystem entries over checked byte-addressable blocks.
 */
#include "cnor/fs/extent.h"
#include "cnor/fs/block/bytes.h"
#include "cnor/fs/path.h"
#include "lh/text.h"
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/types.h"
#include "lh/size/limits.h"
#include "lh/bool.h"
#include "lh/null.h"

/**
 * @brief Resolve a native cookie to its file metadata.
 * @param[in,out] volume Live serialized volume.
 * @param[in] cookie Native nonzero entry index.
 * @return Borrowed entry or null when invalid.
 */
static cnor_fs_extent_entry_t *
entry(cnor_fs_extent_t *volume, lh_uint32_t cookie)
{
    return cookie && cookie <= volume->count ? &volume->entries[cookie - 1u] : LH_NULL;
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
open_file(void *context, const char *path, cnor_fs_mode_t mode, lh_uint32_t *file)
{
    cnor_fs_extent_t *volume = context;
    for (lh_size_t i = 0; i < volume->count; ++i)
    {
        if (lh_text_equal(volume->entries[i].path, path))
        {
            if (mode != CNOR_FS_READ && (!volume->entries[i].writable || !volume->block->write))
            {
                return LH_FALSE;
            }
            *file = (lh_uint32_t)(i + 1u);
            return LH_TRUE;
        }
    }
    return LH_FALSE;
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
read_file(void *context, lh_uint32_t file, lh_uint64_t offset, lh_uint8_t *data, lh_size_t size,
          lh_size_t *actual)
{
    cnor_fs_extent_t *volume = context;
    cnor_fs_extent_entry_t *e = entry(volume, file);
    if (!e)
    {
        return LH_FALSE;
    }
    if (offset >= e->size)
    {
        *actual = 0;
        return LH_TRUE;
    }
    lh_uint64_t available = e->size - offset;
    lh_size_t take = available < size ? (lh_size_t)available : size;
    if (!cnor_fs_block_bytes_read(volume->block, e->offset + offset, data, take, volume->scratch,
                                  volume->scratch_size))
    {
        return LH_FALSE;
    }
    *actual = take;
    return LH_TRUE;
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
write_file(void *context, lh_uint32_t file, lh_uint64_t offset, const lh_uint8_t *data,
           lh_size_t size, lh_size_t *actual)
{
    cnor_fs_extent_t *volume = context;
    cnor_fs_extent_entry_t *e = entry(volume, file);
    if (!e || !e->writable || offset > e->size || size > e->capacity - offset ||
        !cnor_fs_block_bytes_write(volume->block, e->offset + offset, data, size, volume->scratch,
                                   volume->scratch_size))
    {
        return LH_FALSE;
    }
    if (offset + size > e->size)
    {
        e->size = offset + size;
    }
    *actual = size;
    return LH_TRUE;
}

/**
 * @brief Report current file length from volatile metadata.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @param[out] bytes Writable current size.
 * @return true on valid cookie.
 */
static lh_bool_t
file_size(void *context, lh_uint32_t file, lh_uint64_t *bytes)
{
    cnor_fs_extent_entry_t *e = entry(context, file);
    if (!e)
    {
        return LH_FALSE;
    }
    *bytes = e->size;
    return LH_TRUE;
}

/**
 * @brief A fixed-extent file has no per-open native allocation.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @return true on valid cookie.
 */
static lh_bool_t
close_file(void *context, lh_uint32_t file)
{
    return entry(context, file) != LH_NULL;
}

/**
 * @brief Measure the length of one terminated path.
 * @param[in] text Readable terminated path.
 * @return Number of bytes before the terminator.
 */
static lh_size_t
text_length(const char *text)
{
    lh_size_t count = 0;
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
same(const char *left, lh_size_t left_length, const char *right, lh_size_t right_length)
{
    if (left_length != right_length)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < left_length; ++i)
    {
        if (left[i] != right[i])
        {
            return LH_FALSE;
        }
    }
    return LH_TRUE;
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
child_of(const char *path, const char *directory, lh_size_t directory_length, const char **name,
         lh_size_t *length, lh_bool_t *child_directory)
{
    if (directory_length)
    {
        for (lh_size_t i = 0; i < directory_length; ++i)
        {
            if (path[i] != directory[i])
            {
                return LH_FALSE;
            }
        }
        if (path[directory_length] != '/')
        {
            return LH_FALSE;
        }
        path += directory_length + 1u;
    }
    lh_size_t count = 0;
    while (path[count] && path[count] != '/')
    {
        ++count;
    }
    if (!count)
    {
        return LH_FALSE;
    }
    *name = path;
    *length = count;
    *child_directory = path[count] == '/';
    return LH_TRUE;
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
repeated(const cnor_fs_extent_entry_t *entries, lh_size_t index, const char *directory,
         lh_size_t directory_length, const char *name, lh_size_t length)
{
    for (lh_size_t i = 0; i < index; ++i)
    {
        const char *other;
        lh_size_t other_length;
        lh_bool_t other_directory;
        if (!child_of(entries[i].path, directory, directory_length, &other, &other_length,
                      &other_directory))
        {
            continue;
        }
        if (same(other, other_length, name, length))
        {
            return LH_TRUE;
        }
    }
    return LH_FALSE;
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
        return LH_FALSE;
    }
    if (!*path)
    {
        metadata->kind = CNOR_FS_KIND_DIRECTORY;
        metadata->size = 0;
        return LH_TRUE;
    }
    for (lh_size_t i = 0; i < volume->count; ++i)
    {
        const cnor_fs_extent_entry_t *e = &volume->entries[i];
        if (lh_text_equal(e->path, path))
        {
            metadata->kind = CNOR_FS_KIND_FILE;
            metadata->size = e->size;
            return LH_TRUE;
        }
    }
    lh_size_t directory_length = text_length(path);
    for (lh_size_t i = 0; i < volume->count; ++i)
    {
        const char *name;
        lh_size_t length;
        lh_bool_t child_directory;
        if (child_of(volume->entries[i].path, path, directory_length, &name, &length,
                     &child_directory))
        {
            metadata->kind = CNOR_FS_KIND_DIRECTORY;
            metadata->size = 0;
            return LH_TRUE;
        }
    }
    return LH_FALSE;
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
    cnor_fs_extent_t *volume = context;
    lh_size_t directory_length;
    lh_size_t position = 0;
    if (!volume || !entry || !path)
    {
        return LH_FALSE;
    }
    directory_length = text_length(path);
    for (lh_size_t i = 0; i < volume->count; ++i)
    {
        const cnor_fs_extent_entry_t *e = &volume->entries[i];
        const char *name;
        lh_size_t length;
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
            return LH_FALSE;
        }
        for (lh_size_t k = 0; k < length; ++k)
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
        return LH_TRUE;
    }
    return LH_FALSE;
}

lh_bool_t
cnor_fs_extent_init(cnor_fs_extent_t *volume, const cnor_fs_block_t *block,
                    cnor_fs_extent_entry_t *entries, lh_size_t count, lh_uint8_t *scratch,
                    lh_size_t scratch_size)
{
    lh_uint64_t capacity;
    if (!volume || !cnor_fs_block_capacity(block, &capacity) || (!entries && count) ||
        count > LH_UINT32_MAX || count > LH_SIZE_MAX / sizeof(*entries) || !scratch ||
        scratch_size < block->geometry.bytes)
    {
        return LH_FALSE;
    }
    for (lh_size_t i = 0; i < count; ++i)
    {
        const cnor_fs_extent_entry_t *e = &entries[i];
        if (!cnor_fs_path_valid(e->path) || !e->capacity || e->size > e->capacity ||
            e->offset > capacity || e->capacity > capacity - e->offset)
        {
            return LH_FALSE;
        }
        for (lh_size_t j = 0; j < i; ++j)
        {
            const cnor_fs_extent_entry_t *other = &entries[j];
            if (lh_text_equal(e->path, other->path) ||
                (e->offset < other->offset + other->capacity &&
                 other->offset < e->offset + e->capacity))
            {
                return LH_FALSE;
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
    volume->fs.write = block->write ? write_file : LH_NULL;
    volume->fs.size = file_size;
    volume->fs.close = close_file;
    volume->fs.stat = stat_path;
    volume->fs.readdir = readdir_path;
    volume->fs.context = volume;
    return LH_TRUE;
}
