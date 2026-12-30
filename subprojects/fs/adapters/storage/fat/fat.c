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

cnor_fat_slot_t *
cnor_fat_open_slot(cnor_fat_t *volume, uint32_t cookie)
{
    return volume && cookie && cookie <= volume->count && volume->slots[cookie - 1u].open
               ? &volume->slots[cookie - 1u]
               : NULL;
}

/**
 * @brief Open an existing regular file via canonical relative names.
 * @param[in,out] context Live volume.
 * @param[in] path Canonical relative pathname.
 * @param[in] mode Requested access, limited to enabled operations.
 * @param[out] file Writable native cookie.
 * @return true only after successful lookup and chain validation.
 */
static bool
open_file(void *context, const char *path, cnor_fs_mode_t mode, uint32_t *file)
{
    cnor_fat_t *volume = context;
    if (!volume || !file || !cnor_fs_path_valid(path) ||
        (mode != CNOR_FS_READ &&
         (!volume->fs.write || (mode != CNOR_FS_WRITE && mode != CNOR_FS_READ_WRITE))))
    {
        return false;
    }
    size_t index = 0;
    while (index < volume->count && volume->slots[index].open)
    {
        ++index;
    }
    if (index == volume->count)
    {
        return false;
    }
    uint8_t entry[CNOR_FAT_ENTRY_BYTES];
    uint32_t directory = volume->geometry.root_cluster;
    for (;;)
    {
        cnor_fat_name_t name;
        if (!cnor_fat_name_parse(&path, &name) || !cnor_fat_lookup(volume, directory, &name, entry))
        {
            return false;
        }
        uint16_t high = cnor_fat_word(entry + CNOR_FAT_HIGH_OFFSET);
        if ((volume->kind == CNOR_FAT_KIND_16 && high) || (high & CNOR_FAT_HIGH_RESERVED))
        {
            return false;
        }
        uint32_t first = cnor_fat_word(entry + CNOR_FAT_LOW_OFFSET);
        first |= (uint32_t)high << (CNOR_FAT_BYTE_SHIFT * sizeof(uint16_t));
        bool is_directory = (entry[CNOR_FAT_ATTR_OFFSET] & CNOR_FAT_ATTR_DIRECTORY) != 0;
        if (!*path)
        {
            if (is_directory ||
                (mode != CNOR_FS_READ && (entry[CNOR_FAT_ATTR_OFFSET] & CNOR_FAT_ATTR_READ_ONLY)))
            {
                return false;
            }
            uint32_t size = cnor_fat_dword(entry + CNOR_FAT_SIZE_OFFSET);
            uint32_t expected = size ? ((size - 1u) >> volume->geometry.cluster_shift) + 1u : 0;
            uint32_t count;
            if ((size && !cnor_fat_chain_length(volume, first, expected, &count)) ||
                (!size && first))
            {
                return false;
            }
            volume->slots[index].first = first;
            volume->slots[index].size = size;
            volume->slots[index].mode = mode;
            volume->slots[index].open = true;
            *file = (uint32_t)(index + 1u);
            return true;
        }
        if (!is_directory || !cnor_fat_valid_cluster(volume, first))
        {
            return false;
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
static bool
read_file(void *context, uint32_t file, uint64_t offset, uint8_t *data, size_t size, size_t *actual)
{
    cnor_fat_t *volume = context;
    cnor_fat_slot_t *s = cnor_fat_open_slot(volume, file);
    if (!s || (s->mode != CNOR_FS_READ && s->mode != CNOR_FS_READ_WRITE) || !actual ||
        (!data && size))
    {
        return false;
    }
    if (offset >= s->size || !size)
    {
        *actual = 0;
        return true;
    }
    uint32_t available = s->size - (uint32_t)offset;
    size_t take = available < size ? (size_t)available : size;
    uint32_t within = (uint32_t)offset & (volume->geometry.cluster_bytes - 1u);
    uint32_t cluster;
    if (!cnor_fat_chain_seek(volume, s->first, (uint32_t)offset, &cluster))
    {
        return false;
    }
    size_t done = 0;
    while (done < take)
    {
        uint32_t room = volume->geometry.cluster_bytes - within;
        size_t chunk = room < take - done ? (size_t)room : take - done;
        if (!cnor_fat_read_bytes(volume, cnor_fat_cluster_offset(volume, cluster) + within,
                                 data + done, chunk))
        {
            return false;
        }
        done += chunk;
        within = 0;
        if (done < take && (!cnor_fat_next_cluster(volume, cluster, &cluster) ||
                            !cnor_fat_valid_cluster(volume, cluster)))
        {
            return false;
        }
    }
    *actual = done;
    return true;
}

/**
 * @brief Query the open file's directory length.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @param[out] size Current length in bytes.
 * @return true for a live cookie.
 */
static bool
file_size(void *context, uint32_t file, uint64_t *size)
{
    cnor_fat_slot_t *s = cnor_fat_open_slot(context, file);
    if (!s || !size)
    {
        return false;
    }
    *size = s->size;
    return true;
}

/**
 * @brief Release a live native open-file slot.
 * @param[in,out] context Live volume.
 * @param[in] file Native cookie.
 * @return true if a slot was released.
 */
static bool
close_file(void *context, uint32_t file)
{
    cnor_fat_slot_t *s = cnor_fat_open_slot(context, file);
    if (!s)
    {
        return false;
    }
    s->open = false;
    return true;
}

bool
cnor_fat_init(cnor_fat_t *volume, cnor_fat_kind_t kind, const cnor_block_t *block, uint64_t base,
              uint64_t length, cnor_fat_slot_t *slots, size_t count, uint8_t *scratch,
              size_t scratch_size)
{
    uint64_t capacity;
    if (!volume || (kind != CNOR_FAT_KIND_16 && kind != CNOR_FAT_KIND_32) ||
        !cnor_block_capacity(block, &capacity) || base > capacity || length > capacity - base ||
        length < CNOR_FAT_BOOT_BYTES || !slots || !count || count > UINT32_MAX ||
        count > SIZE_MAX / sizeof(*slots) || !scratch || scratch_size < block->geometry.bytes)
    {
        return false;
    }
    volume->kind = kind;
    volume->block = block;
    volume->base = base;
    volume->length = length;
    volume->scratch = scratch;
    volume->scratch_size = scratch_size;
    if (!cnor_fat_geometry(volume))
    {
        return false;
    }
    volume->slots = slots;
    volume->count = count;
    for (size_t i = 0; i < count; ++i)
    {
        slots[i].open = false;
        slots[i].mode = CNOR_FS_READ;
        slots[i].first = 0;
        slots[i].size = 0;
    }
    volume->fs.open = open_file;
    volume->fs.read = read_file;
    volume->fs.write = NULL;
    volume->fs.size = file_size;
    volume->fs.close = close_file;
    volume->fs.context = volume;
    return true;
}
