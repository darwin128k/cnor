/**
 * @file
 * @brief Interoperability test with an independently formatted FAT16 or FAT32 disk image.
 */
#include "adapters/storage/fat16/fat16.h"
#include "adapters/storage/fat32/fat32.h"
#include "adapters/storage/ramdisk/ramdisk.h"
#include "cnor/vfs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Return test failure at the assertion site.
 * @param[in] condition Test assertion.
 */
#ifndef CHECK
#    define CHECK(condition)                                                                       \
        do                                                                                         \
        {                                                                                          \
            if (!(condition))                                                                      \
            {                                                                                      \
                fprintf(stderr, "line %d: %s\n", __LINE__, #condition);                            \
                return 1;                                                                          \
            }                                                                                      \
        } while (0)
#endif
/**
 * @brief Larger test disk logical block size in bytes.
 */
#ifndef IMAGE_SECTOR
#    define IMAGE_SECTOR 4096u
#endif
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
 * @brief Compare every file byte read through the VFS against the original host file.
 * @param[in] argc Argument count.
 * @param[in] argv Image and reference file paths, FAT variant and optional block size selector.
 * @return Zero when both data and read-only semantics agree.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 4 || argc == 5);
    bool wide = !strcmp(argv[3], "32");
    CHECK(wide || !strcmp(argv[3], "16"));
    size_t image_size, expected_size;
    uint8_t *image = load_image(argv[1], &image_size);
    uint8_t *expected = load_image(argv[2], &expected_size);
    CHECK(image && expected);
    cnor_ramdisk_t disk;
    CHECK(cnor_ramdisk_init(&disk, image, image_size, argc == 5 ? IMAGE_SECTOR : 512u, false));
    cnor_fat_t volume;
    cnor_fat_slot_t slots[2];
    uint8_t scratch[IMAGE_SECTOR], buffer[997];
    CHECK(wide ? cnor_fat32_init(&volume, &disk.block, 0, image_size, slots, 2, scratch,
                                 sizeof(scratch))
               : cnor_fat16_init(&volume, &disk.block, 0, image_size, slots, 2, scratch,
                                 sizeof(scratch)));
    const char *path = "/disk/long folder/long payload file.txt";
    cnor_vfs_t vfs;
    cnor_vfs_mount_t mount = {0}, *mounts[1];
    cnor_vfs_file_t file = {0};
    CHECK(cnor_vfs_init(&vfs, mounts, 1));
    CHECK(cnor_vfs_mount(&vfs, &mount, "disk", &volume.fs));
    CHECK(!cnor_vfs_open(&vfs, path, CNOR_FS_WRITE, &file));
    CHECK(cnor_vfs_open(&vfs, path, CNOR_FS_READ, &file));
    uint64_t bytes;
    CHECK(cnor_vfs_size(&file, &bytes) && bytes == expected_size);
    size_t offset = 0;
    while (offset < expected_size)
    {
        size_t actual;
        CHECK(cnor_vfs_read(&file, buffer, sizeof(buffer), &actual));
        CHECK(actual && actual <= expected_size - offset);
        CHECK(!memcmp(buffer, expected + offset, actual));
        offset += actual;
    }
    size_t actual;
    CHECK(cnor_vfs_read(&file, buffer, sizeof(buffer), &actual) && !actual);
    CHECK(cnor_vfs_close(&file) && cnor_vfs_unmount(&mount));
    printf("FAT%s image: %zu bytes matched through VFS\n", argv[3], offset);
    free(expected);
    free(image);
    return 0;
}
