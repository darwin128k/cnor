/**
 * @file
 * @brief Native VFS ELF proof over the same portable storage contracts.
 */
#include "targets/qemu/program/storage/load.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/extent.h"
#include "cnor/sys/process/load/file.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Maximum test executable file length and pre-provisioned disk extent.
 */
#ifndef CNOR_QEMU_STORAGE_BYTES
#    define CNOR_QEMU_STORAGE_BYTES 131072u
#endif /* CNOR_QEMU_STORAGE_BYTES */
/**
 * @brief Logical block size of the test RAM disk.
 */
#ifndef CNOR_QEMU_STORAGE_BLOCK
#    define CNOR_QEMU_STORAGE_BLOCK 512u
#endif /* CNOR_QEMU_STORAGE_BLOCK */

/**
 * @brief Volatile backing image for the temporary filesystem.
 */
static lh_u8_t disk_bytes[CNOR_QEMU_STORAGE_BYTES];
/**
 * @brief Sector scratch for partial block transfers.
 */
static lh_u8_t sector[CNOR_QEMU_STORAGE_BLOCK];
/**
 * @brief Separate bounded ELF read buffer; never aliases disk storage.
 */
static lh_u8_t executable[CNOR_QEMU_STORAGE_BYTES];

lh_bool_t
cnor_qemu_program_storage_load(cnor_process_pages_t *pages, const lh_u8_t *bytes, lh_usize_t size,
                               const cnor_process_load_config_t *config,
                               cnor_process_image_t *image)
{
    cnor_fs_ramdisk_t disk;
    cnor_fs_extent_t volume;
    cnor_fs_extent_entry_t entry = {"bin/probe.elf", 0, sizeof(disk_bytes), 0, lh_bool_true};
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount;
    mount.owner = lh_null;
    cnor_fs_vfs_mount_t *slots[1];
    cnor_fs_vfs_file_t file;
    file.mount = lh_null;
    if (!bytes || !size || size > sizeof(disk_bytes) ||
        !cnor_fs_ramdisk_init(&disk, disk_bytes, sizeof(disk_bytes), CNOR_QEMU_STORAGE_BLOCK,
                              lh_bool_true) ||
        !cnor_fs_extent_init(&volume, &disk.block, &entry, 1, sector, sizeof(sector)) ||
        !cnor_fs_vfs_init(&vfs, slots, 1) || !cnor_fs_vfs_mount(&vfs, &mount, "ram", &volume.fs))
    {
        return lh_bool_false;
    }
    lh_bool_t opened = cnor_fs_vfs_open(&vfs, "/ram/bin/probe.elf", CNOR_FS_WRITE, &file);
    lh_usize_t actual;
    lh_bool_t ok = opened && cnor_fs_vfs_write(&file, bytes, size, &actual) && actual == size &&
                   cnor_fs_block_flush(&disk.block);
    if (opened)
    {
        ok = cnor_fs_vfs_close(&file) && ok;
    }
    if (ok && cnor_fs_vfs_open(&vfs, "/ram/bin/probe.elf", CNOR_FS_READ, &file))
    {
        ok = cnor_sys_process_load_elf_file(pages, &file, executable, sizeof(executable), config,
                                            image);
        ok = cnor_fs_vfs_close(&file) && ok;
    }
    else
    {
        ok = lh_bool_false;
    }
    return cnor_fs_vfs_unmount(&mount) && ok;
}
