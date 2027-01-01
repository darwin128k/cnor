/**
 * @file
 * @brief Change a directory record in place or move it to another directory.
 */
#include "cnor/fs/fat/rename.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/directory.h"
#include "cnor/fs/fat/entry.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/name.h"
#include "cnor/fs/block.h"
#include "cnor/fs/path.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Mark of a deleted record.
 */
static const lh_u8_t deleted = CNOR_FS_FAT_DELETED;

/**
 * @brief Find an entry that may get another name.
 * @param[in] volume Live volume.
 * @param[in] path Canonical relative path of the entry.
 * @param[out] directory First cluster of its directory, zero for the fixed FAT16 root.
 * @param[out] record Complete directory record.
 * @param[out] address Volume offset of the record.
 * @return true for an existing entry that is neither read-only nor an open file.
 */
static lh_bool_t
find(const cnor_fs_fat_t *volume, const char *path, lh_u32_t *directory, lh_u8_t *record,
     lh_u64_t *address)
{
    /* A parsed name is large; this scope ends before the next one is needed. */
    cnor_fs_fat_name_t name;
    if (!cnor_fs_fat_parent(volume, path, directory, &name, lh_null) ||
        !cnor_fs_fat_lookup(volume, *directory, &name, record, address) ||
        (record[CNOR_FS_FAT_ATTR_OFFSET] & CNOR_FS_FAT_ATTR_READ_ONLY))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < volume->count; ++i)
    {
        if (volume->slots[i].open && volume->slots[i].record == *address)
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

/**
 * @brief Prove that a path does not lead through a directory.
 * @param[in] volume Live volume.
 * @param[in] path Canonical relative path with existing parent directories.
 * @param[in] cluster First cluster of the directory.
 * @return true if none of the parents is this directory.
 */
static lh_bool_t
outside(const cnor_fs_fat_t *volume, const char *path, lh_u32_t cluster)
{
    lh_u32_t current = volume->geometry.root_cluster;
    for (;;)
    {
        cnor_fs_fat_name_t name;
        if (!cnor_fs_fat_name_parse(&path, &name))
        {
            return lh_bool_false;
        }
        if (!*path)
        {
            return lh_bool_true;
        }
        if (!cnor_fs_fat_enter(volume, &name, &current) || current == cluster)
        {
            return lh_bool_false;
        }
    }
}

/**
 * @brief Point the parent link of a directory to another directory.
 * @param[in] volume Live volume.
 * @param[in] cluster First cluster of the directory.
 * @param[in] parent First cluster of its parent, zero for the fixed FAT16 root.
 * @return true after the write; false also if the directory has no parent link.
 */
static lh_bool_t
attach(const cnor_fs_fat_t *volume, lh_u32_t cluster, lh_u32_t parent)
{
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    lh_u64_t offset = cnor_fs_fat_cluster_offset(volume, cluster) + sizeof(record);
    if (!cnor_fs_fat_read_bytes(volume, offset, record, sizeof(record)) || record[0] != '.' ||
        record[1] != '.' || !(record[CNOR_FS_FAT_ATTR_OFFSET] & CNOR_FS_FAT_ATTR_DIRECTORY))
    {
        return lh_bool_false;
    }
    /* A link to the root is always stored as zero, also where the root has a cluster. */
    cnor_fs_fat_entry_first(record, parent == volume->geometry.root_cluster ? 0u : parent);
    return cnor_fs_fat_write_bytes(volume, offset, record, sizeof(record));
}

/**
 * @brief Take a new record back after a failure.
 * @param[in] volume Live volume.
 * @param[in] entry Record whose storage was attempted.
 */
static void
withdraw(const cnor_fs_fat_t *volume, const cnor_fs_fat_entry_t *entry)
{
    lh_u8_t mark;
    /* The record never reached its place if that is still free. */
    if (entry->vacancy.record &&
        cnor_fs_fat_read_bytes(volume, entry->vacancy.record, &mark, sizeof(mark)) && mark &&
        mark != deleted)
    {
        (void)cnor_fs_fat_write_bytes(volume, entry->vacancy.record, &deleted, sizeof(deleted));
        (void)cnor_fs_block_flush(volume->block);
    }
}

/**
 * @brief Move a record to another directory.
 * @param[in] volume Live volume.
 * @param[in,out] entry Complete new record with its place.
 * @param[in] directory First cluster of the old directory, zero for the fixed FAT16 root.
 * @param[in] address Volume offset of the old record.
 * @param[in] moved First cluster of a moved directory, zero for a file.
 * @return true once only the new record is left.
 */
static lh_bool_t
move(const cnor_fs_fat_t *volume, cnor_fs_fat_entry_t *entry, lh_u32_t directory, lh_u64_t address,
     lh_u32_t moved)
{
    if (!cnor_fs_fat_entry_store(volume, entry))
    {
        withdraw(volume, entry);
        return lh_bool_false;
    }
    if ((moved && !attach(volume, moved, entry->directory)) ||
        !cnor_fs_fat_write_bytes(volume, address, &deleted, sizeof(deleted)))
    {
        if (moved)
        {
            (void)attach(volume, moved, directory);
        }
        withdraw(volume, entry);
        return lh_bool_false;
    }
    return cnor_fs_fat_directory_strip(volume, directory, address) &&
           cnor_fs_block_flush(volume->block);
}

/**
 * @brief Rename one file or directory.
 * @param[in,out] context Live serialized writable volume.
 * @param[in] from Canonical relative path of the entry.
 * @param[in] to Canonical relative path that does not exist yet.
 * @return true once only the new name is left.
 */
static lh_bool_t
rename_path(void *context, const char *from, const char *to)
{
    cnor_fs_fat_t *volume = context;
    lh_u32_t directory;
    lh_u32_t moved;
    lh_u64_t address;
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    cnor_fs_fat_entry_t entry;
    if (!volume || !cnor_fs_path_valid(from) || !cnor_fs_path_valid(to) ||
        !find(volume, from, &directory, record, &address) ||
        !cnor_fs_fat_first_cluster(volume, record, &moved))
    {
        return lh_bool_false;
    }
    if (!(record[CNOR_FS_FAT_ATTR_OFFSET] & CNOR_FS_FAT_ATTR_DIRECTORY))
    {
        moved = 0;
    }
    else if (!cnor_fs_fat_valid_cluster(volume, moved) || !outside(volume, to, moved))
    {
        return lh_bool_false;
    }
    if (!cnor_fs_fat_entry_prepare(volume, to, &entry))
    {
        return lh_bool_false;
    }
    /* Everything but the name and its case stays as it was. */
    for (lh_usize_t i = CNOR_FS_FAT_NAME_BYTES; i < sizeof(record); ++i)
    {
        if (i != CNOR_FS_FAT_CASE_OFFSET)
        {
            entry.record[i] = record[i];
        }
    }
    if (entry.directory != directory)
    {
        return move(volume, &entry, directory, address, moved);
    }
    /* A long name does not belong to the new record and is ignored until it is erased. */
    return cnor_fs_fat_write_bytes(volume, address, entry.record, sizeof(entry.record)) &&
           cnor_fs_block_flush(volume->block) &&
           cnor_fs_fat_directory_strip(volume, directory, address) &&
           cnor_fs_block_flush(volume->block);
}

lh_bool_t
cnor_fs_fat_rename_enable(cnor_fs_fat_t *volume)
{
    if (!volume || !volume->fs.write)
    {
        return lh_bool_false;
    }
    volume->fs.rename = rename_path;
    return lh_bool_true;
}
