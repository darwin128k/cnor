/**
 * @file
 * @brief Directory traversal with shared short and long filename matching.
 */
#include "cnor/fs/fat/directory.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/lfn.h"
#include "lh/core/memory/std.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Position of a bounded scan over one directory.
 */
struct cnor_fs_fat_cursor
{
    /**
     * @brief Cluster holding the current region, zero for the fixed root.
     */
    lh_u32_t cluster;
    /**
     * @brief Record index within the current region.
     */
    lh_u32_t index;
    /**
     * @brief Number of records in the current region.
     */
    lh_u32_t records;
    /**
     * @brief Byte offset of the current region.
     */
    lh_u64_t offset;
    /**
     * @brief Volume offset of the last reported record.
     */
    lh_u64_t reported;
    /**
     * @brief Number of further clusters the scan may enter.
     */
    lh_u32_t remaining;
    /**
     * @brief Long-name records collected for the next live record.
     */
    cnor_fs_fat_lfn_t pending;
    /**
     * @brief Whether the directory has no further records.
     */
    lh_bool_t finished;
    /**
     * @brief Whether a directory record could not be read.
     */
    lh_bool_t failed;
};

/**
 * @brief Place a scan at the first record of a directory.
 * @param[in] volume Live volume with validated geometry.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] clusters Verified number of clusters in the directory chain.
 * @param[out] cursor Fresh scan position.
 */
static void
begin(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_u32_t clusters,
      struct cnor_fs_fat_cursor *cursor)
{
    cursor->cluster = directory;
    cursor->index = 0;
    cursor->remaining = directory ? clusters - 1u : 0u;
    cursor->finished = lh_bool_false;
    cursor->failed = lh_bool_false;
    if (directory)
    {
        cursor->records = volume->geometry.cluster_bytes / CNOR_FS_FAT_ENTRY_BYTES;
        cursor->offset = cnor_fs_fat_cluster_offset(volume, directory);
    }
    else
    {
        cursor->records = volume->geometry.root_entries;
        cursor->offset = volume->geometry.root;
    }
    cnor_fs_fat_lfn_reset(&cursor->pending);
}

/**
 * @brief Move a scan to the next record of the directory.
 * @param[in] volume Live volume with validated geometry.
 * @param[in,out] cursor Scan position.
 * @return true when a further record exists.
 */
static lh_bool_t
advance(const cnor_fs_fat_t *volume, struct cnor_fs_fat_cursor *cursor)
{
    if (++cursor->index < cursor->records)
    {
        return lh_bool_true;
    }
    if (!cursor->cluster || !cursor->remaining)
    {
        cursor->finished = lh_bool_true;
        return lh_bool_false;
    }
    lh_u32_t next;
    if (!cnor_fs_fat_next_cluster(volume, cursor->cluster, &next) ||
        next == CNOR_FS_FAT_CHAIN_END || !cnor_fs_fat_valid_cluster(volume, next))
    {
        cursor->finished = lh_bool_true;
        return lh_bool_false;
    }
    --cursor->remaining;
    cursor->cluster = next;
    cursor->index = 0;
    cursor->offset = cnor_fs_fat_cluster_offset(volume, next);
    cursor->records = volume->geometry.cluster_bytes / CNOR_FS_FAT_ENTRY_BYTES;
    return lh_bool_true;
}

/**
 * @brief Read the next live record of a directory with its collected long name.
 * @param[in] volume Live volume with validated geometry.
 * @param[in,out] cursor Scan position.
 * @param[out] record Complete live directory record.
 * @param[out] long_name Long-name sequence collected for the record.
 * @return true when a live record was reported.
 *
 * Deleted records, volume labels, reserved records and long-name records are
 * not reported. The links to the current and the parent directory are skipped.
 */
static lh_bool_t
next_live(const cnor_fs_fat_t *volume, struct cnor_fs_fat_cursor *cursor, lh_u8_t *record,
          cnor_fs_fat_lfn_t *long_name)
{
    while (!cursor->finished)
    {
        lh_u8_t entry[CNOR_FS_FAT_ENTRY_BYTES];
        lh_u64_t address = cursor->offset + (lh_u64_t)cursor->index * CNOR_FS_FAT_ENTRY_BYTES;
        if (!cnor_fs_fat_read_bytes(volume, address, entry, sizeof(entry)))
        {
            cursor->failed = lh_bool_true;
            cursor->finished = lh_bool_true;
            return lh_bool_false;
        }
        advance(volume, cursor);
        if (!entry[0])
        {
            cursor->finished = lh_bool_true;
            return lh_bool_false;
        }
        if (entry[0] == CNOR_FS_FAT_DELETED)
        {
            cnor_fs_fat_lfn_reset(&cursor->pending);
            continue;
        }
        lh_u8_t attr = entry[CNOR_FS_FAT_ATTR_OFFSET];
        if (attr == CNOR_FS_FAT_LFN_ATTR)
        {
            cnor_fs_fat_lfn_add(&cursor->pending, entry);
            continue;
        }
        /*
         * A whole-structure assignment of this size becomes a call to the C
         * library memcpy on some freestanding targets, and the native
         * compositions link no C library. The shared byte mechanism copies the
         * sequence instead, and it keeps the pending state independent.
         */
        cnor_fs_fat_lfn_t collected;
        lh_memory_std_copy(&collected, &cursor->pending, sizeof(collected));
        cnor_fs_fat_lfn_reset(&cursor->pending);
        if (attr & (CNOR_FS_FAT_ATTR_VOLUME | CNOR_FS_FAT_ATTR_RESERVED))
        {
            continue;
        }
        if (entry[0] == '.' && (entry[1] == ' ' || entry[1] == '.'))
        {
            continue;
        }
        for (lh_usize_t i = 0; i < CNOR_FS_FAT_ENTRY_BYTES; ++i)
        {
            record[i] = entry[i];
        }
        cursor->reported = address;
        lh_memory_std_copy(long_name, &collected, sizeof(*long_name));
        return lh_bool_true;
    }
    return lh_bool_false;
}

lh_bool_t
cnor_fs_fat_lookup(const cnor_fs_fat_t *volume, lh_u32_t directory, const cnor_fs_fat_name_t *name,
                   lh_u8_t *result, lh_u64_t *address)
{
    lh_u32_t clusters = 1u;
    struct cnor_fs_fat_cursor cursor;
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    cnor_fs_fat_lfn_t long_name;
    lh_bool_t found = lh_bool_false;
    if (!volume || !name || !result)
    {
        return lh_bool_false;
    }
    if (directory && !cnor_fs_fat_chain_length(volume, directory, 0u, &clusters))
    {
        return lh_bool_false;
    }
    begin(volume, directory, clusters, &cursor);
    while (next_live(volume, &cursor, record, &long_name))
    {
        lh_bool_t matches = cnor_fs_fat_short_matches(record, name) ||
                            cnor_fs_fat_lfn_matches(&long_name, record, name);
        if (!matches)
        {
            continue;
        }
        if (found)
        {
            /* An ambiguous name cannot be resolved on a read-only volume. */
            return lh_bool_false;
        }
        for (lh_usize_t i = 0; i < CNOR_FS_FAT_ENTRY_BYTES; ++i)
        {
            result[i] = record[i];
        }
        if (address)
        {
            *address = cursor.reported;
        }
        found = lh_bool_true;
    }
    return cursor.failed ? lh_bool_false : found;
}

lh_bool_t
cnor_fs_fat_first_cluster(const cnor_fs_fat_t *volume, const lh_u8_t *record, lh_u32_t *cluster)
{
    lh_u16_t high = cnor_fs_fat_word(record + CNOR_FS_FAT_HIGH_OFFSET);
    if ((volume->kind == CNOR_FS_FAT_KIND_16 && high) || (high & CNOR_FS_FAT_HIGH_RESERVED))
    {
        return lh_bool_false;
    }
    *cluster = ((lh_u32_t)high << (CNOR_FS_FAT_BYTE_SHIFT * sizeof(lh_u16_t))) |
               cnor_fs_fat_word(record + CNOR_FS_FAT_LOW_OFFSET);
    return lh_bool_true;
}

lh_bool_t
cnor_fs_fat_enter(const cnor_fs_fat_t *volume, const cnor_fs_fat_name_t *name, lh_u32_t *directory)
{
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    return cnor_fs_fat_lookup(volume, *directory, name, record, lh_null) &&
           (record[CNOR_FS_FAT_ATTR_OFFSET] & CNOR_FS_FAT_ATTR_DIRECTORY) &&
           cnor_fs_fat_first_cluster(volume, record, directory) &&
           cnor_fs_fat_valid_cluster(volume, *directory);
}

lh_bool_t
cnor_fs_fat_parent(const cnor_fs_fat_t *volume, const char *path, lh_u32_t *directory,
                   cnor_fs_fat_name_t *name, const char **last)
{
    lh_u32_t current = volume->geometry.root_cluster;
    for (;;)
    {
        const char *component = path;
        if (!cnor_fs_fat_name_parse(&path, name))
        {
            return lh_bool_false;
        }
        if (!*path)
        {
            *directory = current;
            if (last)
            {
                *last = component;
            }
            return lh_bool_true;
        }
        if (!cnor_fs_fat_enter(volume, name, &current))
        {
            return lh_bool_false;
        }
    }
}

lh_bool_t
cnor_fs_fat_directory_vacancy(const cnor_fs_fat_t *volume, lh_u32_t directory,
                              const cnor_fs_fat_name_t *name, lh_u32_t records,
                              cnor_fs_fat_vacancy_t *vacancy)
{
    lh_u32_t clusters = 1u;
    struct cnor_fs_fat_cursor cursor;
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    cnor_fs_fat_lfn_t long_name;
    if (directory && !cnor_fs_fat_chain_length(volume, directory, 0u, &clusters))
    {
        return lh_bool_false;
    }
    begin(volume, directory, clusters, &cursor);
    while (next_live(volume, &cursor, record, &long_name))
    {
        if (cnor_fs_fat_short_matches(record, name) ||
            cnor_fs_fat_lfn_matches(&long_name, record, name))
        {
            return lh_bool_false;
        }
    }
    if (cursor.failed)
    {
        return lh_bool_false;
    }
    lh_u32_t total = directory
                         ? clusters * (volume->geometry.cluster_bytes / CNOR_FS_FAT_ENTRY_BYTES)
                         : volume->geometry.root_entries;
    lh_u32_t position = 0;
    vacancy->first = 0;
    vacancy->records = records;
    begin(volume, directory, clusters, &cursor);
    while (position < total && position - vacancy->first < records)
    {
        lh_u8_t mark;
        if (!cnor_fs_fat_read_bytes(
                volume, cursor.offset + (lh_u64_t)cursor.index * CNOR_FS_FAT_ENTRY_BYTES, &mark,
                sizeof(mark)))
        {
            return lh_bool_false;
        }
        if (!mark)
        {
            break;
        }
        ++position;
        if (mark != CNOR_FS_FAT_DELETED)
        {
            vacancy->first = position;
        }
        if (!advance(volume, &cursor) && position != total)
        {
            return lh_bool_false;
        }
    }
    lh_u32_t after = vacancy->first + records;
    vacancy->end = position;
    vacancy->missing = after > total ? after - total : 0u;
    vacancy->follower = position < after && after < total;
    return lh_bool_true;
}

lh_bool_t
cnor_fs_fat_directory_address(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_u32_t position,
                              lh_u64_t *address)
{
    lh_u32_t cluster;
    lh_u32_t offset = position * CNOR_FS_FAT_ENTRY_BYTES;
    if (!directory)
    {
        *address = volume->geometry.root + offset;
        return position < volume->geometry.root_entries;
    }
    if (!cnor_fs_fat_chain_seek(volume, directory, offset, &cluster))
    {
        return lh_bool_false;
    }
    *address = cnor_fs_fat_cluster_offset(volume, cluster) +
               (offset & (volume->geometry.cluster_bytes - 1u));
    return lh_bool_true;
}

lh_bool_t
cnor_fs_fat_list(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_usize_t index,
                 cnor_fs_fat_listing_t *listing)
{
    lh_u32_t clusters = 1u;
    struct cnor_fs_fat_cursor cursor;
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    cnor_fs_fat_lfn_t long_name;
    lh_usize_t position = 0;
    if (!volume || !listing)
    {
        return lh_bool_false;
    }
    if (directory && !cnor_fs_fat_chain_length(volume, directory, 0u, &clusters))
    {
        return lh_bool_false;
    }
    begin(volume, directory, clusters, &cursor);
    while (next_live(volume, &cursor, record, &long_name))
    {
        if (position < index)
        {
            ++position;
            continue;
        }
        for (lh_usize_t i = 0; i < CNOR_FS_FAT_ENTRY_BYTES; ++i)
        {
            listing->entry[i] = record[i];
        }
        listing->count = 0;
        listing->long_name = lh_bool_false;
        if (cnor_fs_fat_lfn_extract(&long_name, record, listing->units, CNOR_FS_FAT_LFN_MAX,
                                    &listing->count))
        {
            listing->long_name = lh_bool_true;
        }
        return lh_bool_true;
    }
    return lh_bool_false;
}

lh_bool_t
cnor_fs_fat_directory_empty(const cnor_fs_fat_t *volume, lh_u32_t directory)
{
    lh_u32_t clusters;
    struct cnor_fs_fat_cursor cursor;
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    cnor_fs_fat_lfn_t long_name;
    if (!cnor_fs_fat_chain_length(volume, directory, 0u, &clusters))
    {
        return lh_bool_false;
    }
    begin(volume, directory, clusters, &cursor);
    return !next_live(volume, &cursor, record, &long_name) && !cursor.failed;
}

/**
 * @brief Compute the volume offset of the record under a scan.
 * @param[in] cursor Scan position.
 * @return Offset of the record.
 */
static lh_u64_t
current(const struct cnor_fs_fat_cursor *cursor)
{
    return cursor->offset + (lh_u64_t)cursor->index * CNOR_FS_FAT_ENTRY_BYTES;
}

/**
 * @brief Long name in front of a record, counted in records from the start of the directory.
 */
struct cnor_fs_fat_span
{
    /**
     * @brief Number of clusters of the directory.
     */
    lh_u32_t clusters;
    /**
     * @brief First record of the long name; the record itself if there is none.
     */
    lh_u32_t start;
    /**
     * @brief Position of the record.
     */
    lh_u32_t end;
};

/**
 * @brief Find the long name in front of a record; it can begin in an earlier cluster.
 * @param[in] volume Live volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] address Volume offset of a record in this directory.
 * @param[out] span Range of the long name.
 * @return true if the directory is readable up to the record.
 */
static lh_bool_t
measure(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_u64_t address,
        struct cnor_fs_fat_span *span)
{
    struct cnor_fs_fat_cursor cursor;
    span->clusters = 1u;
    span->start = 0;
    span->end = 0;
    if (directory && !cnor_fs_fat_chain_length(volume, directory, 0u, &span->clusters))
    {
        return lh_bool_false;
    }
    begin(volume, directory, span->clusters, &cursor);
    while (current(&cursor) != address)
    {
        lh_u8_t entry[CNOR_FS_FAT_ENTRY_BYTES];
        if (!cnor_fs_fat_read_bytes(volume, current(&cursor), entry, sizeof(entry)) ||
            !advance(volume, &cursor))
        {
            return lh_bool_false;
        }
        ++span->end;
        if (entry[0] == CNOR_FS_FAT_DELETED ||
            entry[CNOR_FS_FAT_ATTR_OFFSET] != CNOR_FS_FAT_LFN_ATTR)
        {
            span->start = span->end;
        }
    }
    return lh_bool_true;
}

/**
 * @brief Mark every record of a long name as deleted.
 * @param[in] volume Live writable volume.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] span Measured range.
 * @return true after all writes.
 */
static lh_bool_t
erase_span(const cnor_fs_fat_t *volume, lh_u32_t directory, const struct cnor_fs_fat_span *span)
{
    static const lh_u8_t deleted = CNOR_FS_FAT_DELETED;
    struct cnor_fs_fat_cursor cursor;
    begin(volume, directory, span->clusters, &cursor);
    for (lh_u32_t i = 0; i < span->end; ++i)
    {
        if ((i >= span->start &&
             !cnor_fs_fat_write_bytes(volume, current(&cursor), &deleted, sizeof(deleted))) ||
            !advance(volume, &cursor))
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

lh_bool_t
cnor_fs_fat_directory_strip(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_u64_t address)
{
    struct cnor_fs_fat_span span;
    return measure(volume, directory, address, &span) && erase_span(volume, directory, &span);
}

lh_bool_t
cnor_fs_fat_directory_erase(const cnor_fs_fat_t *volume, lh_u32_t directory, lh_u64_t address)
{
    static const lh_u8_t deleted = CNOR_FS_FAT_DELETED;
    struct cnor_fs_fat_span span;
    return measure(volume, directory, address, &span) &&
           cnor_fs_fat_write_bytes(volume, address, &deleted, sizeof(deleted)) &&
           erase_span(volume, directory, &span);
}
