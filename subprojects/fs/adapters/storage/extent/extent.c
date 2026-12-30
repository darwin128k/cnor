/**
 * @file
 * @brief Fixed pre-provisioned filesystem entries over checked byte-addressable blocks.
 */
#include "adapters/storage/extent/extent.h"
#include "cnor/block/bytes.h"
#include "cnor/fs/path.h"
#include "cnor/text.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Resolve a native cookie to its file metadata.
 * @param[in,out] volume Live serialized volume.
 * @param[in] cookie Native nonzero entry index.
 * @return Borrowed entry or null when invalid.
 */
static cnor_extent_entry_t *
entry(cnor_extent_t *volume, cnor_uint32_t cookie)
{
    return cookie && cookie <= volume->count ? &volume->entries[cookie - 1u] : CNOR_NULL;
}

/**
 * @brief Open a pre-provisioned file without modifying metadata.
 * @param[in,out] context Live volume.
 * @param[in] path Canonical relative pathname.
 * @param[in] mode Requested access.
 * @param[out] file Writable native cookie.
 * @return true if file exists and requested access is allowed.
 */
static cnor_bool_t
open_file(void *context, const char *path, cnor_fs_mode_t mode, cnor_uint32_t *file)
{
    cnor_extent_t *volume = context;
    for (cnor_size_t i = 0; i < volume->count; ++i)
    {
        if (cnor_text_equal(volume->entries[i].path, path))
        {
            if (mode != CNOR_FS_READ && (!volume->entries[i].writable || !volume->block->write))
            {
                return CNOR_FALSE;
            }
            *file = (cnor_uint32_t)(i + 1u);
            return CNOR_TRUE;
        }
    }
    return CNOR_FALSE;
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
static cnor_bool_t
read_file(void *context, cnor_uint32_t file, cnor_uint64_t offset, cnor_uint8_t *data,
          cnor_size_t size, cnor_size_t *actual)
{
    cnor_extent_t *volume = context;
    cnor_extent_entry_t *e = entry(volume, file);
    if (!e)
    {
        return CNOR_FALSE;
    }
    if (offset >= e->size)
    {
        *actual = 0;
        return CNOR_TRUE;
    }
    cnor_uint64_t available = e->size - offset;
    cnor_size_t take = available < size ? (cnor_size_t)available : size;
    if (!cnor_block_bytes_read(volume->block, e->offset + offset, data, take, volume->scratch,
                               volume->scratch_size))
    {
        return CNOR_FALSE;
    }
    *actual = take;
    return CNOR_TRUE;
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
static cnor_bool_t
write_file(void *context, cnor_uint32_t file, cnor_uint64_t offset, const cnor_uint8_t *data,
           cnor_size_t size, cnor_size_t *actual)
{
    cnor_extent_t *volume = context;
    cnor_extent_entry_t *e = entry(volume, file);
    if (!e || !e->writable || offset > e->size || size > e->capacity - offset ||
        !cnor_block_bytes_write(volume->block, e->offset + offset, data, size, volume->scratch,
                                volume->scratch_size))
    {
        return CNOR_FALSE;
    }
    if (offset + size > e->size)
    {
        e->size = offset + size;
    }
    *actual = size;
    return CNOR_TRUE;
}

/**
 * @brief Report current file length from volatile metadata.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @param[out] bytes Writable current size.
 * @return true on valid cookie.
 */
static cnor_bool_t
file_size(void *context, cnor_uint32_t file, cnor_uint64_t *bytes)
{
    cnor_extent_entry_t *e = entry(context, file);
    if (!e)
    {
        return CNOR_FALSE;
    }
    *bytes = e->size;
    return CNOR_TRUE;
}

/**
 * @brief A fixed-extent file has no per-open native allocation.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @return true on valid cookie.
 */
static cnor_bool_t
close_file(void *context, cnor_uint32_t file)
{
    return entry(context, file) != CNOR_NULL;
}

cnor_bool_t
cnor_extent_init(cnor_extent_t *volume, const cnor_block_t *block, cnor_extent_entry_t *entries,
                 cnor_size_t count, cnor_uint8_t *scratch, cnor_size_t scratch_size)
{
    cnor_uint64_t capacity;
    if (!volume || !cnor_block_capacity(block, &capacity) || (!entries && count) ||
        count > CNOR_UINT32_MAX || count > CNOR_SIZE_MAX / sizeof(*entries) || !scratch ||
        scratch_size < block->geometry.bytes)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        const cnor_extent_entry_t *e = &entries[i];
        if (!cnor_fs_path_valid(e->path) || !e->capacity || e->size > e->capacity ||
            e->offset > capacity || e->capacity > capacity - e->offset)
        {
            return CNOR_FALSE;
        }
        for (cnor_size_t j = 0; j < i; ++j)
        {
            const cnor_extent_entry_t *other = &entries[j];
            if (cnor_text_equal(e->path, other->path) ||
                (e->offset < other->offset + other->capacity &&
                 other->offset < e->offset + e->capacity))
            {
                return CNOR_FALSE;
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
    volume->fs.write = block->write ? write_file : CNOR_NULL;
    volume->fs.size = file_size;
    volume->fs.close = close_file;
    volume->fs.context = volume;
    return CNOR_TRUE;
}
