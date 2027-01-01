/**
 * @file
 * @brief FAT volume on a whole native disk, common to all boards.
 */
#ifndef CNOR_QEMU_DISK_H
#define CNOR_QEMU_DISK_H

#include "cnor/fs/block.h"
#include "cnor/fs/clock.h"
#include "cnor/fs/fat.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Files that can be open on the disk at the same time.
 */
#ifndef CNOR_QEMU_DISK_FILES
#    define CNOR_QEMU_DISK_FILES 4u
#endif /* CNOR_QEMU_DISK_FILES */
/**
 * @brief Largest supported block size in bytes.
 */
#ifndef CNOR_QEMU_DISK_BLOCK_BYTES
#    define CNOR_QEMU_DISK_BLOCK_BYTES 512u
#endif /* CNOR_QEMU_DISK_BLOCK_BYTES */

/**
 * @brief Stable storage of one mounted volume.
 */
struct cnor_qemu_disk
{
    /**
     * @brief FAT16 or FAT32 volume.
     */
    cnor_fs_fat_t volume;
    /**
     * @brief Open files.
     */
    cnor_fs_fat_slot_t files[CNOR_QEMU_DISK_FILES];
    /**
     * @brief Transfer scratch.
     */
    lh_u8_t scratch[CNOR_QEMU_DISK_BLOCK_BYTES];
};
/**
 * @brief Alias for the storage of one mounted volume.
 */
typedef struct cnor_qemu_disk cnor_qemu_disk_t;

/**
 * @brief Recognize a FAT volume that occupies a disk without a partition table.
 * Its files can be extended and shortened, its files and directories created, renamed and removed.
 * @param[out] disk Stable storage, kept while the provider is used.
 * @param[in] block Initialized writable disk, kept as well.
 * @param[in] clock Clock that dates all changes, kept as well.
 * @return Provider to mount, or NULL if there is no supported volume.
 */
const cnor_fs_t *
cnor_qemu_disk_open(cnor_qemu_disk_t *disk, const cnor_fs_block_t *block,
                    const cnor_fs_clock_t *clock);

#endif /* CNOR_QEMU_DISK_H */
