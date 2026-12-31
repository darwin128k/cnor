/**
 * @file
 * @brief Native VFS ELF proof over the same portable storage contracts.
 */
#include "targets/qemu/program/storage/load.h"
#include "adapters/storage/ramdisk/ramdisk.h"
#include "adapters/storage/extent/extent.h"
#include "cnor/process/load/file.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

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
static cnor_uint8_t disk_bytes[CNOR_QEMU_STORAGE_BYTES];
/**
 * @brief Sector scratch for partial block transfers.
 */
static cnor_uint8_t sector[CNOR_QEMU_STORAGE_BLOCK];
/**
 * @brief Separate bounded ELF read buffer; never aliases disk storage.
 */
static cnor_uint8_t executable[CNOR_QEMU_STORAGE_BYTES];

cnor_bool_t
cnor_qemu_program_storage_load(cnor_process_pages_t *pages, const cnor_uint8_t *bytes,
                               cnor_size_t size, const cnor_process_load_config_t *config,
                               cnor_process_image_t *image)
{
    cnor_ramdisk_t disk;
    cnor_extent_t volume;
    cnor_extent_entry_t entry = {"bin/probe.elf", 0, sizeof(disk_bytes), 0, CNOR_TRUE};
    cnor_vfs_t vfs;
    cnor_vfs_mount_t mount;
    mount.owner = CNOR_NULL;
    cnor_vfs_mount_t *slots[1];
    cnor_vfs_file_t file;
    file.mount = CNOR_NULL;
    if (!bytes || !size || size > sizeof(disk_bytes) ||
        !cnor_ramdisk_init(&disk, disk_bytes, sizeof(disk_bytes), CNOR_QEMU_STORAGE_BLOCK,
                           CNOR_TRUE) ||
        !cnor_extent_init(&volume, &disk.block, &entry, 1, sector, sizeof(sector)) ||
        !cnor_vfs_init(&vfs, slots, 1) || !cnor_vfs_mount(&vfs, &mount, "ram", &volume.fs))
    {
        return CNOR_FALSE;
    }
    cnor_bool_t opened = cnor_vfs_open(&vfs, "/ram/bin/probe.elf", CNOR_FS_WRITE, &file);
    cnor_size_t actual;
    cnor_bool_t ok = opened && cnor_vfs_write(&file, bytes, size, &actual) && actual == size &&
                     cnor_block_flush(&disk.block);
    if (opened)
    {
        ok = cnor_vfs_close(&file) && ok;
    }
    if (ok && cnor_vfs_open(&vfs, "/ram/bin/probe.elf", CNOR_FS_READ, &file))
    {
        ok =
            cnor_process_load_elf_file(pages, &file, executable, sizeof(executable), config, image);
        ok = cnor_vfs_close(&file) && ok;
    }
    else
    {
        ok = CNOR_FALSE;
    }
    return cnor_vfs_unmount(&mount) && ok;
}
