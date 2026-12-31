/**
 * @file
 * @brief Directory traversal with shared short and long filename matching.
 */
#include "adapters/storage/fat/directory.h"
#include "adapters/storage/fat/chain.h"
#include "adapters/storage/fat/layout.h"
#include "adapters/storage/fat/lfn.h"
#include "cnor/memory/bytes.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Position of a bounded scan over one directory.
 */
struct cnor_fat_cursor
{
    /**
     * @brief Cluster holding the current region, zero for the fixed root.
     */
    cnor_uint32_t cluster;
    /**
     * @brief Record index within the current region.
     */
    cnor_uint32_t index;
    /**
     * @brief Number of records in the current region.
     */
    cnor_uint32_t records;
    /**
     * @brief Byte offset of the current region.
     */
    cnor_uint64_t offset;
    /**
     * @brief Number of further clusters the scan may enter.
     */
    cnor_uint32_t remaining;
    /**
     * @brief Long-name records collected for the next live record.
     */
    cnor_fat_lfn_t pending;
    /**
     * @brief Whether the directory has no further records.
     */
    cnor_bool_t finished;
    /**
     * @brief Whether a directory record could not be read.
     */
    cnor_bool_t failed;
};

/**
 * @brief Place a scan at the first record of a directory.
 * @param[in] volume Live volume with validated geometry.
 * @param[in] directory First cluster, or zero for the fixed FAT16 root.
 * @param[in] clusters Verified number of clusters in the directory chain.
 * @param[out] cursor Fresh scan position.
 */
static void
begin(const cnor_fat_t *volume, cnor_uint32_t directory, cnor_uint32_t clusters,
      struct cnor_fat_cursor *cursor)
{
    cursor->cluster = directory;
    cursor->index = 0;
    cursor->remaining = directory ? clusters - 1u : 0u;
    cursor->finished = CNOR_FALSE;
    cursor->failed = CNOR_FALSE;
    if (directory)
    {
        cursor->records = volume->geometry.cluster_bytes / CNOR_FAT_ENTRY_BYTES;
        cursor->offset = cnor_fat_cluster_offset(volume, directory);
    }
    else
    {
        cursor->records = volume->geometry.root_entries;
        cursor->offset = volume->geometry.root;
    }
    cnor_fat_lfn_reset(&cursor->pending);
}

/**
 * @brief Move a scan to the next record of the directory.
 * @param[in] volume Live volume with validated geometry.
 * @param[in,out] cursor Scan position.
 * @return true when a further record exists.
 */
static cnor_bool_t
advance(const cnor_fat_t *volume, struct cnor_fat_cursor *cursor)
{
    if (++cursor->index < cursor->records)
    {
        return CNOR_TRUE;
    }
    if (!cursor->cluster || !cursor->remaining)
    {
        cursor->finished = CNOR_TRUE;
        return CNOR_FALSE;
    }
    cnor_uint32_t next;
    if (!cnor_fat_next_cluster(volume, cursor->cluster, &next) || next == CNOR_FAT_CHAIN_END ||
        !cnor_fat_valid_cluster(volume, next))
    {
        cursor->finished = CNOR_TRUE;
        return CNOR_FALSE;
    }
    --cursor->remaining;
    cursor->cluster = next;
    cursor->index = 0;
    cursor->offset = cnor_fat_cluster_offset(volume, next);
    cursor->records = volume->geometry.cluster_bytes / CNOR_FAT_ENTRY_BYTES;
    return CNOR_TRUE;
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
static cnor_bool_t
next_live(const cnor_fat_t *volume, struct cnor_fat_cursor *cursor, cnor_uint8_t *record,
          cnor_fat_lfn_t *long_name)
{
    while (!cursor->finished)
    {
        cnor_uint8_t entry[CNOR_FAT_ENTRY_BYTES];
        cnor_uint64_t address =
            cursor->offset + (cnor_uint64_t)cursor->index * CNOR_FAT_ENTRY_BYTES;
        if (!cnor_fat_read_bytes(volume, address, entry, sizeof(entry)))
        {
            cursor->failed = CNOR_TRUE;
            cursor->finished = CNOR_TRUE;
            return CNOR_FALSE;
        }
        advance(volume, cursor);
        if (!entry[0])
        {
            cursor->finished = CNOR_TRUE;
            return CNOR_FALSE;
        }
        if (entry[0] == CNOR_FAT_DELETED)
        {
            cnor_fat_lfn_reset(&cursor->pending);
            continue;
        }
        cnor_uint8_t attr = entry[CNOR_FAT_ATTR_OFFSET];
        if (attr == CNOR_FAT_LFN_ATTR)
        {
            cnor_fat_lfn_add(&cursor->pending, entry);
            continue;
        }
        /*
         * A whole-structure assignment of this size becomes a call to the C
         * library memcpy on some freestanding targets, and the native
         * compositions link no C library. The shared byte mechanism copies the
         * sequence instead, and it keeps the pending state independent.
         */
        cnor_fat_lfn_t collected;
        cnor_memory_bytes_copy(&collected, &cursor->pending, sizeof(collected));
        cnor_fat_lfn_reset(&cursor->pending);
        if (attr & (CNOR_FAT_ATTR_VOLUME | CNOR_FAT_ATTR_RESERVED))
        {
            continue;
        }
        if (entry[0] == '.' && (entry[1] == ' ' || entry[1] == '.'))
        {
            continue;
        }
        for (cnor_size_t i = 0; i < CNOR_FAT_ENTRY_BYTES; ++i)
        {
            record[i] = entry[i];
        }
        cnor_memory_bytes_copy(long_name, &collected, sizeof(*long_name));
        return CNOR_TRUE;
    }
    return CNOR_FALSE;
}

cnor_bool_t
cnor_fat_lookup(const cnor_fat_t *volume, cnor_uint32_t directory, const cnor_fat_name_t *name,
                cnor_uint8_t *result)
{
    cnor_uint32_t clusters = 1u;
    struct cnor_fat_cursor cursor;
    cnor_uint8_t record[CNOR_FAT_ENTRY_BYTES];
    cnor_fat_lfn_t long_name;
    cnor_bool_t found = CNOR_FALSE;
    if (!volume || !name || !result)
    {
        return CNOR_FALSE;
    }
    if (directory && !cnor_fat_chain_length(volume, directory, 0u, &clusters))
    {
        return CNOR_FALSE;
    }
    begin(volume, directory, clusters, &cursor);
    while (next_live(volume, &cursor, record, &long_name))
    {
        cnor_bool_t matches =
            cnor_fat_short_matches(record, name) || cnor_fat_lfn_matches(&long_name, record, name);
        if (!matches)
        {
            continue;
        }
        if (found)
        {
            /* An ambiguous name cannot be resolved on a read-only volume. */
            return CNOR_FALSE;
        }
        for (cnor_size_t i = 0; i < CNOR_FAT_ENTRY_BYTES; ++i)
        {
            result[i] = record[i];
        }
        found = CNOR_TRUE;
    }
    return cursor.failed ? CNOR_FALSE : found;
}

cnor_bool_t
cnor_fat_list(const cnor_fat_t *volume, cnor_uint32_t directory, cnor_size_t index,
              cnor_fat_listing_t *listing)
{
    cnor_uint32_t clusters = 1u;
    struct cnor_fat_cursor cursor;
    cnor_uint8_t record[CNOR_FAT_ENTRY_BYTES];
    cnor_fat_lfn_t long_name;
    cnor_size_t position = 0;
    if (!volume || !listing)
    {
        return CNOR_FALSE;
    }
    if (directory && !cnor_fat_chain_length(volume, directory, 0u, &clusters))
    {
        return CNOR_FALSE;
    }
    begin(volume, directory, clusters, &cursor);
    while (next_live(volume, &cursor, record, &long_name))
    {
        if (position < index)
        {
            ++position;
            continue;
        }
        for (cnor_size_t i = 0; i < CNOR_FAT_ENTRY_BYTES; ++i)
        {
            listing->entry[i] = record[i];
        }
        listing->count = 0;
        listing->long_name = CNOR_FALSE;
        if (cnor_fat_lfn_extract(&long_name, record, listing->units, CNOR_FAT_LFN_MAX,
                                 &listing->count))
        {
            listing->long_name = CNOR_TRUE;
        }
        return CNOR_TRUE;
    }
    return CNOR_FALSE;
}
