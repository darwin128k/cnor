/**
 * @file
 * @brief Native ELF proof on an independently formatted read-only FAT16 image.
 */
#include "targets/qemu/program/storage/fatload.h"
#include "adapters/storage/fat16/fat16.h"
#include "targets/qemu/program/storage/fatdisk.h"
#include "cnor/process/load/file.h"

/**
 * @brief Size limit for the original independently linked test executable.
 */
#ifndef CNOR_QEMU_FAT_EXECUTABLE_BYTES
#    define CNOR_QEMU_FAT_EXECUTABLE_BYTES 131072u
#endif
/**
 * @brief Logical block size of the embedded disk image.
 */
#ifndef CNOR_QEMU_FAT_BLOCK
#    define CNOR_QEMU_FAT_BLOCK 512u
#endif
/**
 * @brief Disjoint sector scratch.
 */
static uint8_t sector[CNOR_QEMU_FAT_BLOCK];
/**
 * @brief Separate bounded ELF read buffer.
 */
static uint8_t executable[CNOR_QEMU_FAT_EXECUTABLE_BYTES];

bool
cnor_qemu_program_fat_load(cnor_process_pages_t *pages, const uint8_t *bytes, size_t size,
                           const cnor_process_load_config_t *config, cnor_process_image_t *image)
{
    uint64_t disk_size;
    cnor_block_t disk;
    cnor_fat16_t volume;
    cnor_fat16_slot_t slot;
    cnor_vfs_t vfs;
    cnor_vfs_mount_t mount;
    cnor_vfs_mount_t *mounts[1];
    cnor_vfs_file_t file;
    mount.owner = NULL;
    file.mount = NULL;
    if (!bytes || !size || size > sizeof(executable) || !cnor_qemu_fatdisk_init(&disk) ||
        !cnor_block_capacity(&disk, &disk_size) ||
        !cnor_fat16_init(&volume, &disk, 0, disk_size, &slot, 1, sector, sizeof(sector)) ||
        !cnor_vfs_init(&vfs, mounts, 1) || !cnor_vfs_mount(&vfs, &mount, "fat", &volume.fs))
    {
        return false;
    }
    bool opened = cnor_vfs_open(&vfs, "/fat/bin/probe.elf", CNOR_FS_READ, &file);
    uint64_t file_size;
    bool ok =
        opened && cnor_vfs_size(&file, &file_size) && file_size == size &&
        cnor_process_load_elf_file(pages, &file, executable, sizeof(executable), config, image);
    for (size_t i = 0; ok && i < size; ++i)
    {
        ok = executable[i] == bytes[i];
    }
    if (opened)
    {
        ok = cnor_vfs_close(&file) && ok;
    }
    return cnor_vfs_unmount(&mount) && ok;
}
