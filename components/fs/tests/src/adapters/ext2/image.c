/**
 * @file
 * @brief Read an independently made ext2 image through the VFS.
 *
 * The case is skipped unless CNOR_TEST_IMAGE names such an image,
 * because the creation tools are not a build dependency.
 */
#include "cnor/fs/ext2.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/vfs.h"
#include "cnor/test/list.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Probe an independently created image for internal consistency.
 * @param[in] path Path of the image file.
 * @return true for consistent content.
 */
static lh_bool_t
probe_image(const char *path)
{
    FILE *file = fopen(path, "rb");
    if (!file)
    {
        fprintf(stderr, "cannot open %s\n", path);
        return false;
    }
    if (fseek(file, 0, SEEK_END))
    {
        fclose(file);
        return false;
    }
    long size = ftell(file);
    if (size < 4096 || fseek(file, 0, SEEK_SET))
    {
        fclose(file);
        return false;
    }
    uint8_t *buffer = malloc((size_t)size);
    if (!buffer)
    {
        fclose(file);
        return false;
    }
    size_t length = fread(buffer, 1, (size_t)size, file);
    fclose(file);
    if (length != (size_t)size)
    {
        free(buffer);
        return false;
    }
    cnor_fs_ramdisk_t disk;
    if (!cnor_fs_ramdisk_init(&disk, buffer, length, 512, false))
    {
        free(buffer);
        return false;
    }
    cnor_fs_ext2_t volume;
    cnor_fs_ext2_slot_t slots[4];
    uint8_t scratch[512];
    if (!cnor_fs_ext2_init(&volume, &disk.block, 0, length, slots, 4, scratch, sizeof(scratch)))
    {
        free(buffer);
        return false;
    }
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount = {0}, *mounts[1];
    cnor_fs_vfs_file_t open_file = {0};
    if (!cnor_fs_vfs_init(&vfs, mounts, 1) || !cnor_fs_vfs_mount(&vfs, &mount, "ext2", &volume.fs))
    {
        free(buffer);
        return false;
    }
    cnor_fs_metadata_t metadata;
    if (!cnor_fs_vfs_stat(&vfs, "/ext2", &metadata) || metadata.kind != CNOR_FS_KIND_DIRECTORY)
    {
        free(buffer);
        return false;
    }
    cnor_fs_entry_t entry;
    size_t index = 0;
    size_t files = 0;
    while (cnor_fs_vfs_readdir(&vfs, "/ext2", index, &entry))
    {
        ++index;
        char name[CNOR_FS_NAME_BYTES];
        char full[CNOR_FS_NAME_BYTES + 16];
        if (entry.length + 1u > sizeof(name))
        {
            free(buffer);
            return false;
        }
        memcpy(name, entry.name, entry.length);
        printf("%04u-%02u-%02u %02u:%02u:%02u %.*s\n", (unsigned)entry.metadata.written.date.year,
               (unsigned)entry.metadata.written.date.month,
               (unsigned)entry.metadata.written.date.day,
               (unsigned)entry.metadata.written.time.hour,
               (unsigned)entry.metadata.written.time.minute,
               (unsigned)entry.metadata.written.time.second, (int)entry.length, entry.name);
        name[entry.length] = '\0';
        snprintf(full, sizeof(full), "/ext2/%s", name);
        if (!cnor_fs_vfs_stat(&vfs, full, &metadata))
        {
            free(buffer);
            return false;
        }
        if (metadata.kind == CNOR_FS_KIND_FILE)
        {
            ++files;
            if (!cnor_fs_vfs_open(&vfs, full, CNOR_FS_READ, &open_file))
            {
                free(buffer);
                return false;
            }
            lh_u64_t size = 0;
            uint8_t data[512];
            size_t actual = 0;
            if (!cnor_fs_vfs_size(&open_file, &size) ||
                !cnor_fs_vfs_read(&open_file, data, sizeof(data), &actual))
            {
                free(buffer);
                return false;
            }
            if (!cnor_fs_vfs_close(&open_file))
            {
                free(buffer);
                return false;
            }
        }
    }
    if (!files || !index)
    {
        free(buffer);
        return false;
    }
    cnor_fs_vfs_unmount(&mount);
    free(buffer);
    return true;
}

/**
 * @brief Read every entry of the root directory of the given image.
 * @param[in,out] test Running test.
 */
static void
test_image(lh_test_t *test)
{
    const char *path = getenv("CNOR_TEST_IMAGE");
    if (!path)
    {
        lh_test_skip(test, "CNOR_TEST_IMAGE names no ext2 image");
        return;
    }
    lh_test_require(test, probe_image(path));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.ext2", "image", test_image),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
