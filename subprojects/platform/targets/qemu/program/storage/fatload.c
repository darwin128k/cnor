/**
 * @file
 * @brief Native ELF proof on an independently formatted read-only FAT image.
 */
#include "targets/qemu/program/storage/fatload.h"
#if defined(CNOR_QEMU_USE_FAT32)
#    include "adapters/storage/fat32/fat32.h"
#else
#    include "adapters/storage/fat16/fat16.h"

#endif /* defined(CNOR_QEMU_USE_FAT32) */
#include "targets/qemu/program/storage/fatdisk.h"
#include "cnor/process/load/file.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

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
static cnor_uint8_t sector[CNOR_QEMU_FAT_BLOCK];
/**
 * @brief Separate bounded ELF read buffer.
 */
static cnor_uint8_t executable[CNOR_QEMU_FAT_EXECUTABLE_BYTES];

cnor_bool_t
cnor_qemu_program_fat_load(cnor_process_pages_t *pages, const cnor_uint8_t *bytes, cnor_size_t size,
                           const cnor_process_load_config_t *config, cnor_process_image_t *image)
{
    cnor_uint64_t disk_size;
    cnor_block_t disk;
    cnor_fat_t volume;
    cnor_fat_slot_t slot;
    cnor_vfs_t vfs;
    cnor_vfs_mount_t mount;
    cnor_vfs_mount_t *mounts[1];
    cnor_vfs_file_t file;
    mount.owner = CNOR_NULL;
    file.mount = CNOR_NULL;
    if (!bytes || !size || size > sizeof(executable) || !cnor_qemu_fatdisk_init(&disk) ||
        !cnor_block_capacity(&disk, &disk_size) ||
#if defined(CNOR_QEMU_USE_FAT32)
        !cnor_fat32_init(&volume, &disk, 0, disk_size, &slot, 1, sector, sizeof(sector)) ||
#else
        !cnor_fat16_init(&volume, &disk, 0, disk_size, &slot, 1, sector, sizeof(sector)) ||

#endif /* defined(CNOR_QEMU_USE_FAT32) */
        !cnor_vfs_init(&vfs, mounts, 1) || !cnor_vfs_mount(&vfs, &mount, "fat", &volume.fs))
    {
        return CNOR_FALSE;
    }
#if defined(CNOR_QEMU_USE_FAT32)
    const char *path = "/fat/long program folder/user process payload.elf";
#else
    const char *path = "/fat/bin/probe.elf";

#endif /* defined(CNOR_QEMU_USE_FAT32) */
    cnor_bool_t opened = cnor_vfs_open(&vfs, path, CNOR_FS_READ, &file);
    cnor_uint64_t file_size;
    cnor_bool_t ok =
        opened && cnor_vfs_size(&file, &file_size) && file_size == size &&
        cnor_process_load_elf_file(pages, &file, executable, sizeof(executable), config, image);
    for (cnor_size_t i = 0; ok && i < size; ++i)
    {
        ok = executable[i] == bytes[i];
    }
    if (opened)
    {
        ok = cnor_vfs_close(&file) && ok;
    }
    return cnor_vfs_unmount(&mount) && ok;
}
