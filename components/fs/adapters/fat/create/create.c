/**
 * @file
 * @brief Store the directory record of a new empty file.
 */
#include "cnor/fs/fat/create.h"
#include "cnor/fs/fat/entry.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/stamp.h"
#include "cnor/fs/path.h"
#include "lh/core/bool.h"

/**
 * @brief Create one empty file.
 * @param[in,out] context Live serialized writable volume.
 * @param[in] path Canonical relative path that does not exist yet.
 * @return true once the record is stored.
 */
static lh_bool_t
create_file(void *context, const char *path)
{
    cnor_fs_fat_t *volume = context;
    cnor_fs_fat_entry_t entry;
    if (!volume || !cnor_fs_path_valid(path) || !cnor_fs_fat_entry_prepare(volume, path, &entry))
    {
        return lh_bool_false;
    }
    entry.record[CNOR_FS_FAT_ATTR_OFFSET] = CNOR_FS_FAT_ATTR_ARCHIVE;
    cnor_fs_fat_stamp_created(volume, entry.record);
    return cnor_fs_fat_entry_store(volume, &entry);
}

lh_bool_t
cnor_fs_fat_create_enable(cnor_fs_fat_t *volume)
{
    if (!volume || !volume->fs.write)
    {
        return lh_bool_false;
    }
    volume->fs.create = create_file;
    return lh_bool_true;
}
