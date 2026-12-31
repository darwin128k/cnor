/**
 * @file
 * @brief Directory traversal with shared short and long filename matching.
 */
#include "cnor/fs/fat/directory.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/lfn.h"
#include "lh/memory/bytes.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief Position of a bounded scan over one directory.
 */
struct cnor_fs_fat_cursor
{
    /**
     * @brief Cluster holding the current region, zero for the fixed root.
     */
    lh_uint32_t cluster;
    /**
     * @brief Record index within the current region.
     */
    lh_uint32_t index;
    /**
     * @brief Number of records in the current region.
     */
    lh_uint32_t records;
    /**
     * @brief Byte offset of the current region.
     */
    lh_uint64_t offset;
    /**
     * @brief Number of further clusters the scan may enter.
     */
    lh_uint32_t remaining;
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
begin(const cnor_fs_fat_t *volume, lh_uint32_t directory, lh_uint32_t clusters,
      struct cnor_fs_fat_cursor *cursor)
{
    cursor->cluster = directory;
    cursor->index = 0;
    cursor->remaining = directory ? clusters - 1u : 0u;
    cursor->finished = LH_FALSE;
    cursor->failed = LH_FALSE;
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
        return LH_TRUE;
    }
    if (!cursor->cluster || !cursor->remaining)
    {
        cursor->finished = LH_TRUE;
        return LH_FALSE;
    }
    lh_uint32_t next;
    if (!cnor_fs_fat_next_cluster(volume, cursor->cluster, &next) ||
        next == CNOR_FS_FAT_CHAIN_END || !cnor_fs_fat_valid_cluster(volume, next))
    {
        cursor->finished = LH_TRUE;
        return LH_FALSE;
    }
    --cursor->remaining;
    cursor->cluster = next;
    cursor->index = 0;
    cursor->offset = cnor_fs_fat_cluster_offset(volume, next);
    cursor->records = volume->geometry.cluster_bytes / CNOR_FS_FAT_ENTRY_BYTES;
    return LH_TRUE;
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
next_live(const cnor_fs_fat_t *volume, struct cnor_fs_fat_cursor *cursor, lh_uint8_t *record,
          cnor_fs_fat_lfn_t *long_name)
{
    while (!cursor->finished)
    {
        lh_uint8_t entry[CNOR_FS_FAT_ENTRY_BYTES];
        lh_uint64_t address = cursor->offset + (lh_uint64_t)cursor->index * CNOR_FS_FAT_ENTRY_BYTES;
        if (!cnor_fs_fat_read_bytes(volume, address, entry, sizeof(entry)))
        {
            cursor->failed = LH_TRUE;
            cursor->finished = LH_TRUE;
            return LH_FALSE;
        }
        advance(volume, cursor);
        if (!entry[0])
        {
            cursor->finished = LH_TRUE;
            return LH_FALSE;
        }
        if (entry[0] == CNOR_FS_FAT_DELETED)
        {
            cnor_fs_fat_lfn_reset(&cursor->pending);
            continue;
        }
        lh_uint8_t attr = entry[CNOR_FS_FAT_ATTR_OFFSET];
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
        lh_memory_bytes_copy(&collected, &cursor->pending, sizeof(collected));
        cnor_fs_fat_lfn_reset(&cursor->pending);
        if (attr & (CNOR_FS_FAT_ATTR_VOLUME | CNOR_FS_FAT_ATTR_RESERVED))
        {
            continue;
        }
        if (entry[0] == '.' && (entry[1] == ' ' || entry[1] == '.'))
        {
            continue;
        }
        for (lh_size_t i = 0; i < CNOR_FS_FAT_ENTRY_BYTES; ++i)
        {
            record[i] = entry[i];
        }
        lh_memory_bytes_copy(long_name, &collected, sizeof(*long_name));
        return LH_TRUE;
    }
    return LH_FALSE;
}

lh_bool_t
cnor_fs_fat_lookup(const cnor_fs_fat_t *volume, lh_uint32_t directory,
                   const cnor_fs_fat_name_t *name, lh_uint8_t *result)
{
    lh_uint32_t clusters = 1u;
    struct cnor_fs_fat_cursor cursor;
    lh_uint8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    cnor_fs_fat_lfn_t long_name;
    lh_bool_t found = LH_FALSE;
    if (!volume || !name || !result)
    {
        return LH_FALSE;
    }
    if (directory && !cnor_fs_fat_chain_length(volume, directory, 0u, &clusters))
    {
        return LH_FALSE;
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
            return LH_FALSE;
        }
        for (lh_size_t i = 0; i < CNOR_FS_FAT_ENTRY_BYTES; ++i)
        {
            result[i] = record[i];
        }
        found = LH_TRUE;
    }
    return cursor.failed ? LH_FALSE : found;
}

lh_bool_t
cnor_fs_fat_list(const cnor_fs_fat_t *volume, lh_uint32_t directory, lh_size_t index,
                 cnor_fs_fat_listing_t *listing)
{
    lh_uint32_t clusters = 1u;
    struct cnor_fs_fat_cursor cursor;
    lh_uint8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    cnor_fs_fat_lfn_t long_name;
    lh_size_t position = 0;
    if (!volume || !listing)
    {
        return LH_FALSE;
    }
    if (directory && !cnor_fs_fat_chain_length(volume, directory, 0u, &clusters))
    {
        return LH_FALSE;
    }
    begin(volume, directory, clusters, &cursor);
    while (next_live(volume, &cursor, record, &long_name))
    {
        if (position < index)
        {
            ++position;
            continue;
        }
        for (lh_size_t i = 0; i < CNOR_FS_FAT_ENTRY_BYTES; ++i)
        {
            listing->entry[i] = record[i];
        }
        listing->count = 0;
        listing->long_name = LH_FALSE;
        if (cnor_fs_fat_lfn_extract(&long_name, record, listing->units, CNOR_FS_FAT_LFN_MAX,
                                    &listing->count))
        {
            listing->long_name = LH_TRUE;
        }
        return LH_TRUE;
    }
    return LH_FALSE;
}
