/**
 * @file
 * @brief Native ELF proof on an independently formatted read-only FAT image.
 */
#include "targets/qemu/program/storage/fatload.h"
#if defined(CNOR_QEMU_USE_FAT32)
#    include "cnor/fs/fat32.h"
#else
#    include "cnor/fs/fat16.h"

#endif /* defined(CNOR_QEMU_USE_FAT32) */
#include "targets/qemu/program/storage/fatdisk.h"
#include "cnor/sys/process/load/file.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Size limit for the original independently linked test executable.
 */
#ifndef CNOR_QEMU_FAT_EXECUTABLE_BYTES
#    define CNOR_QEMU_FAT_EXECUTABLE_BYTES 131072u
#endif /* CNOR_QEMU_FAT_EXECUTABLE_BYTES */
/**
 * @brief Logical block size of the embedded disk image.
 */
#ifndef CNOR_QEMU_FAT_BLOCK
#    define CNOR_QEMU_FAT_BLOCK 512u
#endif /* CNOR_QEMU_FAT_BLOCK */
/**
 * @brief Disjoint sector scratch.
 */
static lh_u8_t sector[CNOR_QEMU_FAT_BLOCK];
/**
 * @brief Separate bounded ELF read buffer.
 */
static lh_u8_t executable[CNOR_QEMU_FAT_EXECUTABLE_BYTES];

lh_bool_t
cnor_qemu_program_fat_load(cnor_process_pages_t *pages, const lh_u8_t *bytes, lh_usize_t size,
                           const cnor_process_load_config_t *config, cnor_process_image_t *image)
{
    lh_u64_t disk_size;
    cnor_fs_block_t disk;
    cnor_fs_fat_t volume;
    cnor_fs_fat_slot_t slot;
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount;
    cnor_fs_vfs_mount_t *mounts[1];
    cnor_fs_vfs_file_t file;
    mount.owner = lh_null;
    file.mount = lh_null;
    if (!bytes || !size || size > sizeof(executable) || !cnor_qemu_fatdisk_init(&disk) ||
        !cnor_fs_block_capacity(&disk, &disk_size) ||
#if defined(CNOR_QEMU_USE_FAT32)
        !cnor_fs_fat32_init(&volume, &disk, 0, disk_size, &slot, 1, sector, sizeof(sector)) ||
#else
        !cnor_fs_fat16_init(&volume, &disk, 0, disk_size, &slot, 1, sector, sizeof(sector)) ||

#endif /* defined(CNOR_QEMU_USE_FAT32) */
        !cnor_fs_vfs_init(&vfs, mounts, 1) || !cnor_fs_vfs_mount(&vfs, &mount, "fat", &volume.fs))
    {
        return lh_bool_false;
    }
#if defined(CNOR_QEMU_USE_FAT32)
    const char *path = "/fat/long program folder/user process payload.elf";
#else
    const char *path = "/fat/bin/probe.elf";

#endif /* defined(CNOR_QEMU_USE_FAT32) */
    lh_bool_t opened = cnor_fs_vfs_open(&vfs, path, CNOR_FS_READ, &file);
    lh_u64_t file_size;
    lh_bool_t ok =
        opened && cnor_fs_vfs_size(&file, &file_size) && file_size == size &&
        cnor_sys_process_load_elf_file(pages, &file, executable, sizeof(executable), config, image);
    for (lh_usize_t i = 0; ok && i < size; ++i)
    {
        ok = executable[i] == bytes[i];
    }
    if (opened)
    {
        ok = cnor_fs_vfs_close(&file) && ok;
    }
    return cnor_fs_vfs_unmount(&mount) && ok;
}
