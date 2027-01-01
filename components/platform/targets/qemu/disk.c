/**
 * @file
 * @brief Open a whole disk as a growing FAT volume or a read-only ext2 volume.
 */
#include "targets/qemu/disk.h"
#include "cnor/fs/ext2.h"
#include "cnor/fs/fat/create.h"
#include "cnor/fs/fat/mkdir.h"
#include "cnor/fs/fat/remove.h"
#include "cnor/fs/fat/rename.h"
#include "cnor/fs/fat/resize.h"
#include "cnor/fs/fat/stamp.h"
#include "cnor/fs/fat/write.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/null.h"

const cnor_fs_t *
cnor_qemu_disk_open(cnor_qemu_disk_t *disk, const cnor_fs_block_t *block,
                    const cnor_fs_clock_t *clock)
{
    static const cnor_fs_fat_kind_t kinds[] = {CNOR_FS_FAT_KIND_32, CNOR_FS_FAT_KIND_16};
    lh_u64_t capacity;
    if (!disk || !cnor_fs_block_capacity(block, &capacity))
    {
        return lh_null;
    }
    for (lh_usize_t i = 0; i < sizeof(kinds) / sizeof(kinds[0]); ++i)
    {
        if (cnor_fs_fat_write_init(&disk->volume, kinds[i], block, 0u, capacity, disk->files,
                                   CNOR_QEMU_DISK_FILES, disk->scratch, sizeof(disk->scratch)) &&
            cnor_fs_fat_resize_enable(&disk->volume) && cnor_fs_fat_create_enable(&disk->volume) &&
            cnor_fs_fat_remove_enable(&disk->volume) && cnor_fs_fat_mkdir_enable(&disk->volume) &&
            cnor_fs_fat_rename_enable(&disk->volume) &&
            cnor_fs_fat_stamp_enable(&disk->volume, clock))
        {
            return &disk->volume.fs;
        }
    }
    if (cnor_fs_ext2_init(&disk->ext2, block, 0u, capacity, disk->ext2_files, CNOR_QEMU_DISK_FILES,
                          disk->scratch, sizeof(disk->scratch)))
    {
        return &disk->ext2.fs;
    }
    return lh_null;
}
