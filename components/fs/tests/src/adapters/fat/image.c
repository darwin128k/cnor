/**
 * @file
 * @brief Interoperability test with an independently formatted FAT16 or FAT32 disk image.
 */
#include "cnor/fs/fat/create.h"
#include "cnor/fs/fat/mkdir.h"
#include "cnor/fs/fat/remove.h"
#include "cnor/fs/fat/rename.h"
#include "cnor/fs/fat/resize.h"
#include "cnor/fs/fat/write.h"
#include "cnor/fs/fat16.h"
#include "cnor/fs/fat32.h"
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
 * @brief Larger test disk logical block size in bytes.
 */
#ifndef IMAGE_SECTOR
#    define IMAGE_SECTOR 4096u
#endif /* IMAGE_SECTOR */
/**
 * @brief Files added to one directory, more than one cluster of records.
 */
#ifndef GROWN_FILES
#    define GROWN_FILES 80u
#endif /* GROWN_FILES */
/**
 * @brief Bytes appended at once.
 */
#ifndef GROWN_LINE
#    define GROWN_LINE 300u
#endif /* GROWN_LINE */
/**
 * @brief Number of appended pieces.
 */
#ifndef GROWN_LINES
#    define GROWN_LINES 40u
#endif /* GROWN_LINES */
/**
 * @brief Final length of the grown file, as expected by the driver script.
 */
#ifndef GROWN_BYTES
#    define GROWN_BYTES 9000u
#endif /* GROWN_BYTES */
/**
 * @brief Read an ordinary host file into test-only allocated storage.
 * @param[in] path Host filename.
 * @param[out] size Byte length on success.
 * @return Owned bytes or null on error.
 */
static uint8_t *
load_image(const char *path, size_t *size)
{
    FILE *file = fopen(path, "rb");
    if (!file)
    {
        return NULL;
    }
    uint8_t *data = NULL;
    if (!fseek(file, 0, SEEK_END))
    {
        long end = ftell(file);
        if (end > 0 && (uintmax_t)end <= SIZE_MAX && !fseek(file, 0, SEEK_SET))
        {
            data = malloc((size_t)end);
            if (data && fread(data, 1, (size_t)end, file) == (size_t)end)
            {
                *size = (size_t)end;
            }
            else
            {
                free(data);
                data = NULL;
            }
        }
    }
    fclose(file);
    return data;
}

/**
 * @brief Save a test-only image for independent filesystem verification.
 * @param[in] path Output host filename.
 * @param[in] data Complete image.
 * @param[in] size Image size in bytes.
 * @return true on successful output and close.
 */
static lh_bool_t
save_image(const char *path, const uint8_t *data, size_t size)
{
    FILE *file = fopen(path, "wb");
    if (!file)
    {
        return false;
    }
    lh_bool_t written = fwrite(data, 1, size, file) == size;
    return fclose(file) == 0 && written;
}

/**
 * @brief Create files on a mounted volume, extend one of them and shorten it again.
 * @param[in,out] test Running test.
 * @param[in,out] vfs Namespace with the volume mounted at /disk.
 */
static void
grow(lh_test_t *test, cnor_fs_vfs_t *vfs)
{
    char path[] = "/disk/long folder/many00";
    cnor_fs_vfs_file_t file = {0};
    uint8_t line[GROWN_LINE];
    size_t actual;
    memset(line, 'G', sizeof(line));
    for (unsigned i = 0; i < GROWN_FILES; ++i)
    {
        path[sizeof(path) - 3u] = (char)('0' + i / 10u);
        path[sizeof(path) - 2u] = (char)('0' + i % 10u);
        lh_test_require(test, cnor_fs_vfs_create(vfs, path));
    }
    lh_test_require(test, cnor_fs_vfs_create(vfs, "/disk/grown.txt"));
    lh_test_require(test, cnor_fs_vfs_open(vfs, "/disk/grown.txt", CNOR_FS_WRITE, &file));
    for (unsigned i = 1; i <= GROWN_LINES; ++i)
    {
        lh_test_require(test, cnor_fs_vfs_resize(&file, i * sizeof(line)));
        lh_test_require(test, cnor_fs_vfs_write(&file, line, sizeof(line), &actual) &&
                                  actual == sizeof(line));
    }
    lh_test_require(test, cnor_fs_vfs_resize(&file, GROWN_BYTES));
    lh_test_require(test, cnor_fs_vfs_close(&file));
    /* An emptied file must not keep a cluster. */
    lh_test_require(test, cnor_fs_vfs_open(vfs, path, CNOR_FS_WRITE, &file));
    lh_test_require(test, cnor_fs_vfs_resize(&file, GROWN_BYTES) && cnor_fs_vfs_resize(&file, 0u));
    lh_test_require(test, cnor_fs_vfs_close(&file));
    lh_test_require(test, cnor_fs_vfs_mkdir(vfs, "/disk/made") &&
                              cnor_fs_vfs_mkdir(vfs, "/disk/made/inner"));
    lh_test_require(test, cnor_fs_vfs_create(vfs, "/disk/made/inner/file.txt"));
    lh_test_require(test,
                    cnor_fs_vfs_mkdir(vfs, "/disk/gone") && cnor_fs_vfs_remove(vfs, "/disk/gone"));
    /* Move a file away and back, then a directory with its contents. */
    lh_test_require(test, cnor_fs_vfs_rename(vfs, "/disk/grown.txt", "/disk/made/inner/other.txt"));
    lh_test_require(test, cnor_fs_vfs_rename(vfs, "/disk/made/inner/other.txt", "/disk/grown.txt"));
    lh_test_require(test, cnor_fs_vfs_rename(vfs, "/disk/made/inner", "/disk/long folder/moved"));
    lh_test_require(test, cnor_fs_vfs_rename(vfs, "/disk/long folder/long removed file.txt",
                                             "/disk/made/gone"));
    lh_test_require(test, cnor_fs_vfs_remove(vfs, "/disk/made/gone"));
    /* Long names in every position, also over the end of a cluster. */
    for (unsigned i = 0; i < GROWN_FILES; ++i)
    {
        char name[] = "/disk/made/A long name with number 00.text";
        name[sizeof(name) - 8u] = (char)('0' + i / 10u);
        name[sizeof(name) - 7u] = (char)('0' + i % 10u);
        lh_test_require(test,
                        cnor_fs_vfs_create(vfs, name) && (i % 3u || cnor_fs_vfs_remove(vfs, name)));
    }
    lh_test_require(test, cnor_fs_vfs_mkdir(vfs, "/disk/Long Made Directory"));
    lh_test_require(test, cnor_fs_vfs_rename(vfs, "/disk/grown.txt",
                                             "/disk/Long Made Directory/Grown \xd0\xb6.txt"));
}

/**
 * @brief Compare every file byte read through the VFS against the original host file.
 *
 * The environment names the input, because an image is not part of this program:
 * CNOR_TEST_IMAGE and CNOR_TEST_PAYLOAD are the image and the expected file,
 * CNOR_TEST_VARIANT is 16 or 32, CNOR_TEST_BLOCK may ask for `large-block`,
 * and CNOR_TEST_OUTPUT names the modified image to write, if there has to be one.
 * @param[in,out] test Running test.
 */
static void
test_image(lh_test_t *test)
{
    const char *path_image = getenv("CNOR_TEST_IMAGE");
    const char *path_expected = getenv("CNOR_TEST_PAYLOAD");
    const char *path_output = getenv("CNOR_TEST_OUTPUT");
    const char *variant = getenv("CNOR_TEST_VARIANT");
    const char *block = getenv("CNOR_TEST_BLOCK");
    if (!path_image)
    {
        lh_test_skip(test, "CNOR_TEST_IMAGE names no FAT image");
        return;
    }
    lh_test_require(test, path_expected && variant);
    lh_bool_t wide = !strcmp(variant, "32");
    lh_test_require(test, wide || !strcmp(variant, "16"));
    size_t image_size, expected_size;
    uint8_t *image = load_image(path_image, &image_size);
    uint8_t *expected = load_image(path_expected, &expected_size);
    lh_test_require(test, image && expected);
    cnor_fs_ramdisk_t disk;
    lh_bool_t overwrite = path_output != NULL;
    lh_bool_t large = block && !strcmp(block, "large-block");
    lh_test_require(test, cnor_fs_ramdisk_init(&disk, image, image_size,
                                               large ? IMAGE_SECTOR : 512u, overwrite));
    cnor_fs_fat_t volume;
    cnor_fs_fat_slot_t slots[2];
    uint8_t scratch[IMAGE_SECTOR], buffer[997];
    lh_test_require(test, wide ? cnor_fs_fat32_init(&volume, &disk.block, 0, image_size, slots, 2,
                                                    scratch, sizeof(scratch))
                               : cnor_fs_fat16_init(&volume, &disk.block, 0, image_size, slots, 2,
                                                    scratch, sizeof(scratch)));
    const char *path = "/disk/long folder/long payload file.txt";
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount = {0}, *mounts[1];
    cnor_fs_vfs_file_t file = {0};
    lh_test_require(test, cnor_fs_vfs_init(&vfs, mounts, 1));
    lh_test_require(test, cnor_fs_vfs_mount(&vfs, &mount, "disk", &volume.fs));
    lh_test_require(test, !cnor_fs_vfs_open(&vfs, path, CNOR_FS_WRITE, &file));
    lh_test_require(test, cnor_fs_vfs_open(&vfs, path, CNOR_FS_READ, &file));
    lh_u64_t bytes;
    lh_test_require(test, cnor_fs_vfs_size(&file, &bytes) && bytes == expected_size);
    size_t offset = 0;
    while (offset < expected_size)
    {
        size_t actual;
        lh_test_require(test, cnor_fs_vfs_read(&file, buffer, sizeof(buffer), &actual));
        lh_test_require(test, actual && actual <= expected_size - offset);
        lh_test_require(test, !memcmp(buffer, expected + offset, actual));
        offset += actual;
    }
    size_t actual;
    lh_test_require(test, cnor_fs_vfs_read(&file, buffer, sizeof(buffer), &actual) && !actual);
    lh_test_require(test, cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&mount));
    if (overwrite)
    {
        lh_test_require(test, cnor_fs_fat_write_init(
                                  &volume, wide ? CNOR_FS_FAT_KIND_32 : CNOR_FS_FAT_KIND_16,
                                  &disk.block, 0, image_size, slots, 2, scratch, sizeof(scratch)));
        lh_test_require(
            test, cnor_fs_fat_create_enable(&volume) && cnor_fs_fat_mkdir_enable(&volume) &&
                      cnor_fs_fat_rename_enable(&volume) && cnor_fs_fat_remove_enable(&volume) &&
                      cnor_fs_fat_resize_enable(&volume));
        lh_test_require(test, cnor_fs_vfs_mount(&vfs, &mount, "disk", &volume.fs));
        grow(test, &vfs);
        lh_test_require(test, cnor_fs_vfs_open(&vfs, path, CNOR_FS_READ_WRITE, &file));
        lh_test_require(test, expected_size > 500u + sizeof(buffer));
        memset(buffer, 'X', sizeof(buffer));
        lh_test_require(test, cnor_fs_vfs_seek(&file, 500));
        lh_test_require(test, cnor_fs_vfs_write(&file, buffer, sizeof(buffer), &actual) &&
                                  actual == sizeof(buffer));
        memcpy(expected + 500, buffer, sizeof(buffer));
        lh_test_require(test, cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&mount));
        lh_test_require(
            test, cnor_fs_fat_init(&volume, wide ? CNOR_FS_FAT_KIND_32 : CNOR_FS_FAT_KIND_16,
                                   &disk.block, 0, image_size, slots, 2, scratch, sizeof(scratch)));
        lh_test_require(test, cnor_fs_vfs_mount(&vfs, &mount, "disk", &volume.fs));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, path, CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_size(&file, &bytes) && bytes == expected_size);
        offset = 0;
        while (offset < expected_size)
        {
            lh_test_require(test, cnor_fs_vfs_read(&file, buffer, sizeof(buffer), &actual));
            lh_test_require(test, actual && actual <= expected_size - offset);
            lh_test_require(test, !memcmp(buffer, expected + offset, actual));
            offset += actual;
        }
        lh_test_require(test, cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&mount));
        lh_test_require(test, save_image(path_output, image, image_size));
        printf("FAT%s overwrite and remount: %zu bytes matched through VFS\n", variant, offset);
    }
    printf("FAT%s image: %zu bytes matched through VFS\n", variant, offset);
    free(expected);
    free(image);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.fat_image", "volume", test_image),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
