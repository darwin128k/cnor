/**
 * @file
 * @brief Bounded FAT lookup and cluster-chain traversal.
 */
#include "cnor/fs/fat.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/directory.h"
#include "cnor/fs/metadata.h"
#include "cnor/fs/path.h"
#include "lh/core/util/addr.h"
#include "lh/core/bit/ops.h"
#include "cnor/fs/utf16.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/date.h"
#include "lh/core/time.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

cnor_fs_fat_slot_t *
cnor_fs_fat_open_slot(cnor_fs_fat_t *volume, lh_u32_t cookie)
{
    return volume && cookie && cookie <= volume->count && volume->slots[cookie - 1u].open
               ? &volume->slots[cookie - 1u]
               : lh_null;
}

/**
 * @brief Open an existing regular file via canonical relative names.
 * @param[in,out] context Live volume.
 * @param[in] path Canonical relative pathname.
 * @param[in] mode Requested access, limited to enabled operations.
 * @param[out] file Writable native cookie.
 * @return true only after successful lookup and chain validation.
 */
static lh_bool_t
open_file(void *context, const char *path, cnor_fs_mode_t mode, lh_u32_t *file)
{
    cnor_fs_fat_t *volume = context;
    if (!volume || !file || !cnor_fs_path_valid(path) ||
        (mode != CNOR_FS_READ &&
         (!volume->fs.write || (mode != CNOR_FS_WRITE && mode != CNOR_FS_READ_WRITE))))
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
    lh_u8_t entry[CNOR_FS_FAT_ENTRY_BYTES];
    lh_u32_t directory;
    lh_u32_t first;
    lh_u64_t address;
    cnor_fs_fat_name_t name;
    if (!cnor_fs_fat_parent(volume, path, &directory, &name, lh_null) ||
        !cnor_fs_fat_lookup(volume, directory, &name, entry, &address) ||
        !cnor_fs_fat_first_cluster(volume, entry, &first))
    {
        return lh_bool_false;
    }
    lh_u8_t attributes = entry[CNOR_FS_FAT_ATTR_OFFSET];
    if ((attributes & CNOR_FS_FAT_ATTR_DIRECTORY) ||
        (mode != CNOR_FS_READ && (attributes & CNOR_FS_FAT_ATTR_READ_ONLY)))
    {
        return lh_bool_false;
    }
    lh_u32_t size = cnor_fs_fat_dword(entry + CNOR_FS_FAT_SIZE_OFFSET);
    lh_u32_t expected = size ? ((size - 1u) >> volume->geometry.cluster_shift) + 1u : 0;
    lh_u32_t count;
    if ((size && !cnor_fs_fat_chain_length(volume, first, expected, &count)) || (!size && first))
    {
        return lh_bool_false;
    }
    volume->slots[index].first = first;
    volume->slots[index].size = size;
    volume->slots[index].record = address;
    volume->slots[index].mode = mode;
    volume->slots[index].modified = lh_bool_false;
    volume->slots[index].verified = lh_bool_false;
    volume->slots[index].cluster = 0;
    volume->slots[index].place = 0;
    volume->slots[index].open = lh_bool_true;
    *file = (lh_u32_t)(index + 1u);
    return lh_bool_true;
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
static lh_bool_t
read_file(void *context, lh_u32_t file, lh_u64_t offset, lh_u8_t *data, lh_usize_t size,
          lh_usize_t *actual)
{
    cnor_fs_fat_t *volume = context;
    cnor_fs_fat_slot_t *s = cnor_fs_fat_open_slot(volume, file);
    if (!s || (s->mode != CNOR_FS_READ && s->mode != CNOR_FS_READ_WRITE) || !actual ||
        (!data && size))
    {
        return lh_bool_false;
    }
    if (offset >= s->size || !size)
    {
        *actual = 0;
        return lh_bool_true;
    }
    lh_u32_t available = s->size - (lh_u32_t)offset;
    lh_usize_t take = available < size ? (lh_usize_t)available : size;
    lh_u32_t within = (lh_u32_t)lh_addr_align_by_offset(offset, volume->geometry.cluster_bytes);
    lh_u32_t cluster;
    if (!cnor_fs_fat_chain_resume(volume, s, (lh_u32_t)offset, &cluster))
    {
        return lh_bool_false;
    }
    lh_usize_t done = 0;
    while (done < take)
    {
        lh_u32_t room = volume->geometry.cluster_bytes - within;
        lh_usize_t chunk = room < take - done ? (lh_usize_t)room : take - done;
        if (!cnor_fs_fat_read_bytes(volume, cnor_fs_fat_cluster_offset(volume, cluster) + within,
                                    data + done, chunk))
        {
            return lh_bool_false;
        }
        done += chunk;
        within = 0;
        if (done < take && (!cnor_fs_fat_next_cluster(volume, cluster, &cluster) ||
                            !cnor_fs_fat_valid_cluster(volume, cluster)))
        {
            return lh_bool_false;
        }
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
    cnor_fs_fat_slot_t *s = cnor_fs_fat_open_slot(context, file);
    if (!s || !size)
    {
        return lh_bool_false;
    }
    *size = s->size;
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
    cnor_fs_fat_slot_t *s = cnor_fs_fat_open_slot(context, file);
    if (!s)
    {
        return lh_bool_false;
    }
    s->open = lh_bool_false;
    return lh_bool_true;
}

/**
 * @brief Resolve the last component of a relative path to its directory record.
 * @param[in] context Live volume.
 * @param[in] path Canonical relative path with at least one component.
 * @param[out] record Complete directory record of the last component.
 * @param[out] cluster Writable first cluster of the record.
 * @return true when the path exists and every parent component is a directory.
 */
static lh_bool_t
resolve(void *context, const char *path, lh_u8_t *record, lh_u32_t *cluster)
{
    cnor_fs_fat_t *volume = context;
    lh_u32_t directory;
    cnor_fs_fat_name_t name;
    return cnor_fs_fat_parent(volume, path, &directory, &name, lh_null) &&
           cnor_fs_fat_lookup(volume, directory, &name, record, lh_null) &&
           cnor_fs_fat_first_cluster(volume, record, cluster);
}

/**
 * @brief Show one short-name character in the case that its record asks for.
 * @param[in] value Stored character.
 * @param[in] lower Whether letters are in lower case.
 * @return Character to show.
 */
static char
shown(lh_u8_t value, lh_bool_t lower)
{
    return (char)(lower && value >= 'A' && value <= 'Z' ? value - 'A' + 'a' : value);
}

/**
 * @brief Write the name of one listed record into a filesystem directory entry.
 * @param[in] listing Listed directory record.
 * @param[out] entry Writable filesystem entry.
 * @return true when the name was written.
 */
static lh_bool_t
listing_name(const cnor_fs_fat_listing_t *listing, cnor_fs_entry_t *entry)
{
    lh_usize_t length = 0;
    if (listing->long_name)
    {
        lh_usize_t written = cnor_fs_utf16_to_utf8(listing->units, listing->count,
                                                   (lh_u8_t *)entry->name, CNOR_FS_NAME_BYTES - 1u);
        if (!written)
        {
            return lh_bool_false;
        }
        entry->name[written] = '\0';
        length = written;
    }
    else
    {
        lh_u8_t flags = listing->entry[CNOR_FS_FAT_CASE_OFFSET];
        lh_usize_t stem = 0;
        while (stem < CNOR_FS_FAT_BASE_BYTES && listing->entry[stem] != ' ')
        {
            ++stem;
        }
        lh_usize_t extension = 0;
        while (extension < CNOR_FS_FAT_EXT_BYTES &&
               listing->entry[CNOR_FS_FAT_BASE_BYTES + extension] != ' ')
        {
            ++extension;
        }
        if (!stem || stem + extension + 2u > CNOR_FS_NAME_BYTES)
        {
            return lh_bool_false;
        }
        for (lh_usize_t i = 0; i < stem; ++i)
        {
            entry->name[i] = shown(listing->entry[i], (flags & CNOR_FS_FAT_CASE_BASE) != 0);
        }
        length = stem;
        if (extension)
        {
            entry->name[length++] = '.';
            for (lh_usize_t i = 0; i < extension; ++i)
            {
                entry->name[length++] = shown(listing->entry[CNOR_FS_FAT_BASE_BYTES + i],
                                              (flags & CNOR_FS_FAT_CASE_EXT) != 0);
            }
        }
        entry->name[length] = '\0';
    }
    entry->length = length;
    return lh_bool_true;
}

/**
 * @brief Decode the time of the last write of a directory record.
 * @param[in] record Complete directory record.
 * @param[out] written Writable time, unchanged if the record holds none.
 */
static void
read_written(const lh_u8_t *record, lh_datetime_t *written)
{
    lh_u32_t date = cnor_fs_fat_word(record + CNOR_FS_FAT_WRITTEN_OFFSET);
    lh_u32_t time = cnor_fs_fat_word(record + CNOR_FS_FAT_WRITTEN_TIME_OFFSET);
    lh_u32_t month = date >> CNOR_FS_FAT_MONTH_SHIFT & CNOR_FS_FAT_MONTH_MASK;
    lh_u32_t day = date & CNOR_FS_FAT_DAY_MASK;
    lh_u32_t hour = time >> CNOR_FS_FAT_HOUR_SHIFT;
    lh_u32_t minute = time >> CNOR_FS_FAT_MINUTE_SHIFT & CNOR_FS_FAT_MINUTE_MASK;
    lh_u32_t second = (time & CNOR_FS_FAT_SECOND_MASK) << 1u;
    if (month < LH_DATE_MONTH_MIN || month > LH_DATE_MONTH_MAX || day < LH_DATE_DAY_MIN ||
        hour > LH_TIME_HOUR_MAX || minute > LH_TIME_MINUTE_MAX || second > LH_TIME_SECOND_MAX)
    {
        return;
    }
    written->date.year = (lh_u16_t)(CNOR_FS_FAT_YEAR_FIRST + (date >> CNOR_FS_FAT_YEAR_SHIFT));
    written->date.month = (lh_u8_t)month;
    written->date.day = (lh_u8_t)day;
    written->time.hour = (lh_u8_t)hour;
    written->time.minute = (lh_u8_t)minute;
    written->time.second = (lh_u8_t)second;
}

/**
 * @brief Translate a directory record into metadata.
 * @param[in] record Complete directory record.
 * @param[out] metadata Writable metadata.
 */
static void
describe(const lh_u8_t *record, cnor_fs_metadata_t *metadata)
{
    if (record[CNOR_FS_FAT_ATTR_OFFSET] & CNOR_FS_FAT_ATTR_DIRECTORY)
    {
        cnor_fs_metadata_set(metadata, CNOR_FS_KIND_DIRECTORY, 0);
    }
    else
    {
        cnor_fs_metadata_set(metadata, CNOR_FS_KIND_FILE,
                             cnor_fs_fat_dword(record + CNOR_FS_FAT_SIZE_OFFSET));
    }
    read_written(record, &metadata->written);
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
    cnor_fs_fat_t *volume = context;
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    lh_u32_t cluster;
    if (!volume || !metadata || !path)
    {
        return lh_bool_false;
    }
    if (!*path)
    {
        cnor_fs_metadata_set(metadata, CNOR_FS_KIND_DIRECTORY, 0);
        return lh_bool_true;
    }
    if (!resolve(volume, path, record, &cluster))
    {
        return lh_bool_false;
    }
    describe(record, metadata);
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
    cnor_fs_fat_t *volume = context;
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    lh_u32_t cluster = 0;
    cnor_fs_fat_listing_t listing;
    if (!volume || !entry || !path)
    {
        return lh_bool_false;
    }
    if (*path)
    {
        if (!resolve(volume, path, record, &cluster) ||
            !(record[CNOR_FS_FAT_ATTR_OFFSET] & CNOR_FS_FAT_ATTR_DIRECTORY) ||
            !cnor_fs_fat_valid_cluster(volume, cluster))
        {
            return lh_bool_false;
        }
    }
    else
    {
        cluster = volume->geometry.root_cluster;
    }
    if (!cnor_fs_fat_list(volume, cluster, index, &listing) || !listing_name(&listing, entry))
    {
        return lh_bool_false;
    }
    describe(listing.entry, &entry->metadata);
    return lh_bool_true;
}

lh_bool_t
cnor_fs_fat_init(cnor_fs_fat_t *volume, cnor_fs_fat_kind_t kind, const cnor_fs_block_t *block,
                 lh_u64_t base, lh_u64_t length, cnor_fs_fat_slot_t *slots, lh_usize_t count,
                 lh_u8_t *scratch, lh_usize_t scratch_size)
{
    lh_u64_t capacity;
    if (!volume || (kind != CNOR_FS_FAT_KIND_16 && kind != CNOR_FS_FAT_KIND_32) ||
        !cnor_fs_block_capacity(block, &capacity) || base > capacity || length > capacity - base ||
        length < CNOR_FS_FAT_BOOT_BYTES || !slots || !count || count > LH_U32_T_MAX ||
        count > LH_USIZE_T_MAX / sizeof(*slots) || !scratch || scratch_size < block->geometry.bytes)
    {
        return lh_bool_false;
    }
    volume->kind = kind;
    volume->block = block;
    volume->base = base;
    volume->length = length;
    volume->scratch = scratch;
    volume->scratch_size = scratch_size;
    volume->clock = lh_null;
    if (!cnor_fs_fat_geometry(volume))
    {
        return lh_bool_false;
    }
    volume->slots = slots;
    volume->count = count;
    for (lh_usize_t i = 0; i < count; ++i)
    {
        slots[i].open = lh_bool_false;
        slots[i].modified = lh_bool_false;
        slots[i].verified = lh_bool_false;
        slots[i].cluster = 0;
        slots[i].place = 0;
        slots[i].mode = CNOR_FS_READ;
        slots[i].first = 0;
        slots[i].size = 0;
        slots[i].record = 0;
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
