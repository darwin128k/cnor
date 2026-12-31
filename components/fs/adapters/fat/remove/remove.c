/**
 * @file
 * @brief Erase a directory record and release its clusters.
 */
#include "cnor/fs/fat/remove.h"
#include "cnor/fs/fat/allocation.h"
#include "cnor/fs/fat/chain.h"
#include "cnor/fs/fat/directory.h"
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
 * @brief Remove one file or one empty directory.
 * @param[in,out] context Live serialized writable volume.
 * @param[in] path Canonical relative path.
 * @return true once the record is gone and its clusters are free.
 */
static lh_bool_t
remove_path(void *context, const char *path)
{
    cnor_fs_fat_t *volume = context;
    lh_u32_t directory;
    lh_u32_t first;
    lh_u32_t count;
    lh_u64_t address;
    lh_u8_t record[CNOR_FS_FAT_ENTRY_BYTES];
    cnor_fs_fat_name_t name;
    if (!volume || !cnor_fs_path_valid(path) ||
        !cnor_fs_fat_parent(volume, path, &directory, &name, lh_null) ||
        !cnor_fs_fat_lookup(volume, directory, &name, record, &address) ||
        !cnor_fs_fat_first_cluster(volume, record, &first) ||
        (record[CNOR_FS_FAT_ATTR_OFFSET] & CNOR_FS_FAT_ATTR_READ_ONLY) ||
        ((record[CNOR_FS_FAT_ATTR_OFFSET] & CNOR_FS_FAT_ATTR_DIRECTORY) &&
         !cnor_fs_fat_directory_empty(volume, first)) ||
        (first && !cnor_fs_fat_chain_length(volume, first, 0u, &count)))
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < volume->count; ++i)
    {
        if (volume->slots[i].open && volume->slots[i].record == address)
        {
            return lh_bool_false;
        }
    }
    return cnor_fs_fat_directory_erase(volume, directory, address) &&
           cnor_fs_block_flush(volume->block) &&
           (!first || cnor_fs_fat_allocation_release(volume, first));
}

lh_bool_t
cnor_fs_fat_remove_enable(cnor_fs_fat_t *volume)
{
    if (!volume || !volume->fs.write)
    {
        return lh_bool_false;
    }
    volume->fs.remove = remove_path;
    return lh_bool_true;
}
