/**
 * @file
 * @brief Bounded FAT lookup and cluster-chain traversal.
 */
#include "adapters/storage/fat/fat.h"
#include "adapters/storage/fat/format.h"
#include "adapters/storage/fat/layout.h"
#include "adapters/storage/fat/chain.h"
#include "adapters/storage/fat/directory.h"
#include "cnor/fs/path.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

cnor_fat_slot_t *
cnor_fat_open_slot(cnor_fat_t *volume, cnor_uint32_t cookie)
{
    return volume && cookie && cookie <= volume->count && volume->slots[cookie - 1u].open
               ? &volume->slots[cookie - 1u]
               : CNOR_NULL;
}

/**
 * @brief Open an existing regular file via canonical relative names.
 * @param[in,out] context Live volume.
 * @param[in] path Canonical relative pathname.
 * @param[in] mode Requested access, limited to enabled operations.
 * @param[out] file Writable native cookie.
 * @return true only after successful lookup and chain validation.
 */
static cnor_bool_t
open_file(void *context, const char *path, cnor_fs_mode_t mode, cnor_uint32_t *file)
{
    cnor_fat_t *volume = context;
    if (!volume || !file || !cnor_fs_path_valid(path) ||
        (mode != CNOR_FS_READ &&
         (!volume->fs.write || (mode != CNOR_FS_WRITE && mode != CNOR_FS_READ_WRITE))))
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
    cnor_uint8_t entry[CNOR_FAT_ENTRY_BYTES];
    cnor_uint32_t directory = volume->geometry.root_cluster;
    for (;;)
    {
        cnor_fat_name_t name;
        if (!cnor_fat_name_parse(&path, &name) || !cnor_fat_lookup(volume, directory, &name, entry))
        {
            return CNOR_FALSE;
        }
        cnor_uint16_t high = cnor_fat_word(entry + CNOR_FAT_HIGH_OFFSET);
        if ((volume->kind == CNOR_FAT_KIND_16 && high) || (high & CNOR_FAT_HIGH_RESERVED))
        {
            return CNOR_FALSE;
        }
        cnor_uint32_t first = cnor_fat_word(entry + CNOR_FAT_LOW_OFFSET);
        first |= (cnor_uint32_t)high << (CNOR_FAT_BYTE_SHIFT * sizeof(cnor_uint16_t));
        cnor_bool_t is_directory = (entry[CNOR_FAT_ATTR_OFFSET] & CNOR_FAT_ATTR_DIRECTORY) != 0;
        if (!*path)
        {
            if (is_directory ||
                (mode != CNOR_FS_READ && (entry[CNOR_FAT_ATTR_OFFSET] & CNOR_FAT_ATTR_READ_ONLY)))
            {
                return CNOR_FALSE;
            }
            cnor_uint32_t size = cnor_fat_dword(entry + CNOR_FAT_SIZE_OFFSET);
            cnor_uint32_t expected =
                size ? ((size - 1u) >> volume->geometry.cluster_shift) + 1u : 0;
            cnor_uint32_t count;
            if ((size && !cnor_fat_chain_length(volume, first, expected, &count)) ||
                (!size && first))
            {
                return CNOR_FALSE;
            }
            volume->slots[index].first = first;
            volume->slots[index].size = size;
            volume->slots[index].mode = mode;
            volume->slots[index].open = CNOR_TRUE;
            *file = (cnor_uint32_t)(index + 1u);
            return CNOR_TRUE;
        }
        if (!is_directory || !cnor_fat_valid_cluster(volume, first))
        {
            return CNOR_FALSE;
        }
        directory = first;
    }
}

/**
 * @brief Read file bytes across cluster boundaries, clipping at EOF.
 * @param[in,out] context Live serialized volume.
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
    cnor_fat_t *volume = context;
    cnor_fat_slot_t *s = cnor_fat_open_slot(volume, file);
    if (!s || (s->mode != CNOR_FS_READ && s->mode != CNOR_FS_READ_WRITE) || !actual ||
        (!data && size))
    {
        return CNOR_FALSE;
    }
    if (offset >= s->size || !size)
    {
        *actual = 0;
        return CNOR_TRUE;
    }
    cnor_uint32_t available = s->size - (cnor_uint32_t)offset;
    cnor_size_t take = available < size ? (cnor_size_t)available : size;
    cnor_uint32_t within = (cnor_uint32_t)offset & (volume->geometry.cluster_bytes - 1u);
    cnor_uint32_t cluster;
    if (!cnor_fat_chain_seek(volume, s->first, (cnor_uint32_t)offset, &cluster))
    {
        return CNOR_FALSE;
    }
    cnor_size_t done = 0;
    while (done < take)
    {
        cnor_uint32_t room = volume->geometry.cluster_bytes - within;
        cnor_size_t chunk = room < take - done ? (cnor_size_t)room : take - done;
        if (!cnor_fat_read_bytes(volume, cnor_fat_cluster_offset(volume, cluster) + within,
                                 data + done, chunk))
        {
            return CNOR_FALSE;
        }
        done += chunk;
        within = 0;
        if (done < take && (!cnor_fat_next_cluster(volume, cluster, &cluster) ||
                            !cnor_fat_valid_cluster(volume, cluster)))
        {
            return CNOR_FALSE;
        }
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
    cnor_fat_slot_t *s = cnor_fat_open_slot(context, file);
    if (!s || !size)
    {
        return CNOR_FALSE;
    }
    *size = s->size;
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
    cnor_fat_slot_t *s = cnor_fat_open_slot(context, file);
    if (!s)
    {
        return CNOR_FALSE;
    }
    s->open = CNOR_FALSE;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_fat_init(cnor_fat_t *volume, cnor_fat_kind_t kind, const cnor_block_t *block,
              cnor_uint64_t base, cnor_uint64_t length, cnor_fat_slot_t *slots, cnor_size_t count,
              cnor_uint8_t *scratch, cnor_size_t scratch_size)
{
    cnor_uint64_t capacity;
    if (!volume || (kind != CNOR_FAT_KIND_16 && kind != CNOR_FAT_KIND_32) ||
        !cnor_block_capacity(block, &capacity) || base > capacity || length > capacity - base ||
        length < CNOR_FAT_BOOT_BYTES || !slots || !count || count > CNOR_UINT32_MAX ||
        count > CNOR_SIZE_MAX / sizeof(*slots) || !scratch || scratch_size < block->geometry.bytes)
    {
        return CNOR_FALSE;
    }
    volume->kind = kind;
    volume->block = block;
    volume->base = base;
    volume->length = length;
    volume->scratch = scratch;
    volume->scratch_size = scratch_size;
    if (!cnor_fat_geometry(volume))
    {
        return CNOR_FALSE;
    }
    volume->slots = slots;
    volume->count = count;
    for (cnor_size_t i = 0; i < count; ++i)
    {
        slots[i].open = CNOR_FALSE;
        slots[i].mode = CNOR_FS_READ;
        slots[i].first = 0;
        slots[i].size = 0;
    }
    volume->fs.open = open_file;
    volume->fs.read = read_file;
    volume->fs.write = CNOR_NULL;
    volume->fs.size = file_size;
    volume->fs.close = close_file;
    volume->fs.context = volume;
    return CNOR_TRUE;
}
