/**
 * @file
 * @brief Build a complete empty directory and then make it visible.
 */
#include "cnor/fs/fat/mkdir.h"
#include "cnor/fs/fat/allocation.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/entry.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/stamp.h"
#include "cnor/fs/path.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Write the links of a directory to itself and to its parent.
 * @param[in] volume Live volume.
 * @param[in] entry Prepared record of the directory with its first cluster.
 * @param[in] cluster First cluster, filled with zeros.
 * @return true after both writes.
 */
static lh_bool_t
write_links(const cnor_fs_fat_t *volume, const cnor_fs_fat_entry_t *entry, lh_u32_t cluster)
{
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    lh_u64_t offset = cnor_fs_fat_cluster_offset(volume, cluster);
    for (lh_usize_t i = 0; i < sizeof(record); ++i)
    {
        record[i] = i < CNOR_FS_FAT_NAME_BYTES ? ' ' : entry->record[i];
    }
    record[CNOR_FS_FAT_CASE_OFFSET] = 0;
    record[0] = '.';
    if (!cnor_fs_fat_write_bytes(volume, offset, record, sizeof(record)))
    {
        return lh_bool_false;
    }
    /* A link to the root is always stored as zero, also where the root has a cluster. */
    record[1] = '.';
    cnor_fs_fat_entry_first(
        record, entry->directory == volume->geometry.root_cluster ? 0u : entry->directory);
    return cnor_fs_fat_write_bytes(volume, offset + sizeof(record), record, sizeof(record));
}

/**
 * @brief Create one empty directory.
 * @param[in,out] context Live serialized writable volume.
 * @param[in] path Canonical relative path that does not exist yet.
 * @return true once the directory is stored.
 */
static lh_bool_t
mkdir_path(void *context, const char *path)
{
    cnor_fs_fat_t *volume = context;
    cnor_fs_fat_entry_t entry;
    lh_u32_t cluster;
    if (!volume || !cnor_fs_path_valid(path) || !cnor_fs_fat_entry_prepare(volume, path, &entry) ||
        !cnor_fs_fat_allocation_append(volume, 0u, 1u, &cluster))
    {
        return lh_bool_false;
    }
    entry.record[CNOR_FS_FAT_ATTR_OFFSET] = CNOR_FS_FAT_ATTR_DIRECTORY;
    cnor_fs_fat_stamp_created(volume, entry.record);
    cnor_fs_fat_entry_first(entry.record, cluster);
    if (write_links(volume, &entry, cluster) && cnor_fs_fat_entry_store(volume, &entry))
    {
        return lh_bool_true;
    }
    (void)cnor_fs_fat_allocation_release(volume, cluster);
    return lh_bool_false;
}

lh_bool_t
cnor_fs_fat_mkdir_enable(cnor_fs_fat_t *volume)
{
    if (!volume || !volume->fs.write)
    {
        return lh_bool_false;
    }
    volume->fs.mkdir = mkdir_path;
    return lh_bool_true;
}
