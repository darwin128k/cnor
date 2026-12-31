/**
 * @file
 * @brief Hosted VFS mounting, regular file access and extent validation tests.
 */
#include "cnor/fs/vfs.h"
#include "cnor/fs/path.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/extent.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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

#endif /* CHECK */

/**
 * @brief Simulate a temporary native close failure.
 */
static lh_bool_t fail_close;

/**
 * @brief A test provider close callback that fails on demand.
 * @param[in,out] context Live extent volume.
 * @param[in] file Native cookie.
 * @return true only after the test releases its temporary failure flag.
 */
static lh_bool_t
retry_close(void *context, uint32_t file)
{
    cnor_fs_extent_t *volume = context;
    return !fail_close && volume->fs.close(context, file);
}

/**
 * @brief Run selected VFS and filesystem tests.
 * @param[in] argc Argument count.
 * @param[in] argv Case selector.
 * @return Zero for success, one for failure, two for unknown test.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    uint8_t media[128], second_media[64], scratch[16], other_scratch[16], data[32];
    memset(media, 0x55, sizeof(media));
    memset(second_media, 0x88, sizeof(second_media));
    const uint8_t text[] = {1, 2, 3, 4, 5, 6, 7};
    cnor_fs_ramdisk_t disk, other_disk;
    CHECK(cnor_fs_ramdisk_init(&disk, media, sizeof(media), 16, true));
    CHECK(cnor_fs_ramdisk_init(&other_disk, second_media, sizeof(second_media), 16, false));
    cnor_fs_extent_entry_t entries[] = {{"bin/test", 3, 32, 0, true}, {"readme", 40, 16, 5, false}};
    cnor_fs_extent_entry_t other_entry = {"bin/test", 0, 16, 5, false};
    cnor_fs_extent_t volume, other_volume;
    CHECK(cnor_fs_extent_init(&volume, &disk.block, entries, 2, scratch, sizeof(scratch)));
    CHECK(cnor_fs_extent_init(&other_volume, &other_disk.block, &other_entry, 1, other_scratch,
                              sizeof(other_scratch)));
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t *slots[2], a = {0}, b = {0};
    cnor_fs_vfs_file_t file = {0}, peer = {0};
    CHECK(cnor_fs_vfs_init(&vfs, slots, 2));
    CHECK(cnor_fs_vfs_mount(&vfs, &a, "ram", &volume.fs));
    size_t actual = 99;
    lh_u64_t size = 0;
    if (!strcmp(argv[1], "read_write"))
    {
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ_WRITE, &file));
        CHECK(cnor_fs_vfs_write(&file, text, sizeof(text), &actual) && actual == sizeof(text));
        CHECK(cnor_fs_vfs_size(&file, &size) && size == sizeof(text));
        CHECK(cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && !actual);
        CHECK(cnor_fs_vfs_seek(&file, 0));
        CHECK(cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == sizeof(text));
        CHECK(!memcmp(text, data, sizeof(text)) && media[2] == 0x55 && media[10] == 0x55);
        CHECK(cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(argv[1], "mounts"))
    {
        CHECK(!cnor_fs_vfs_mount(&vfs, &b, "ram", &other_volume.fs));
        CHECK(!cnor_fs_vfs_mount(&vfs, &b, "bad/path", &other_volume.fs));
        CHECK(cnor_fs_vfs_mount(&vfs, &b, "other", &other_volume.fs));
        CHECK(cnor_fs_vfs_open(&vfs, "/other/bin/test", CNOR_FS_READ, &file));
        CHECK(cnor_fs_vfs_read(&file, data, 5, &actual) && actual == 5 && data[0] == 0x88);
        CHECK(!cnor_fs_vfs_unmount(&b));
        CHECK(cnor_fs_vfs_unmount(&a));
        CHECK(cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&b));
        return 0;
    }
    else if (!strcmp(argv[1], "paths"))
    {
        CHECK(!cnor_fs_vfs_open(&vfs, "ram/bin/test", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/ram", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/ram/bin/../test", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/ram//bin/test", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/ram/bin/test/", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/ram/bin/./test", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/ram/bin/missing", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/rama/bin/test", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_path_valid("bin\\test"));
    }
    else if (!strcmp(argv[1], "permissions"))
    {
        CHECK(!cnor_fs_vfs_open(&vfs, "/ram/readme", CNOR_FS_WRITE, &file));
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/readme", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_write(&file, text, 1, &actual) && actual == 99);
        CHECK(cnor_fs_vfs_close(&file));
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_WRITE, &file));
        CHECK(!cnor_fs_vfs_read(&file, data, 1, &actual) && actual == 99);
        CHECK(cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(argv[1], "lifetime"))
    {
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ_WRITE, &file));
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, &peer));
        CHECK(!cnor_fs_vfs_unmount(&a));
        cnor_fs_vfs_file_t copied = file;
        CHECK(!cnor_fs_vfs_close(&copied) && !cnor_fs_vfs_read(&copied, data, 1, &actual));
        CHECK(cnor_fs_vfs_write(&file, text, sizeof(text), &actual));
        CHECK(cnor_fs_vfs_read(&peer, data, 1, &actual) && actual == 1 && data[0] == text[0]);
        CHECK(cnor_fs_vfs_close(&file) && !cnor_fs_vfs_unmount(&a));
        CHECK(cnor_fs_vfs_close(&peer) && cnor_fs_vfs_unmount(&a));
        return 0;
    }
    else if (!strcmp(argv[1], "close_retry"))
    {
        CHECK(cnor_fs_vfs_unmount(&a));
        cnor_fs_t provider = volume.fs;
        provider.close = retry_close;
        CHECK(cnor_fs_vfs_mount(&vfs, &a, "ram", &provider));
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, &file));
        fail_close = true;
        CHECK(!cnor_fs_vfs_close(&file) && !cnor_fs_vfs_unmount(&a));
        CHECK(cnor_fs_vfs_size(&file, &size) && size == 0);
        fail_close = false;
        CHECK(cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&a));
        return 0;
    }
    else if (!strcmp(argv[1], "bounds"))
    {
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ_WRITE, &file));
        CHECK(cnor_fs_vfs_seek(&file, 1));
        CHECK(!cnor_fs_vfs_write(&file, text, 1, &actual) && actual == 99);
        CHECK(cnor_fs_vfs_seek(&file, 0));
        CHECK(cnor_fs_vfs_write(&file, text, sizeof(text), &actual));
        CHECK(cnor_fs_vfs_seek(&file, UINT64_MAX));
        CHECK(!cnor_fs_vfs_write(&file, text, 1, &actual));
        CHECK(cnor_fs_vfs_seek(&file, 5));
        CHECK(!cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
        CHECK(cnor_fs_vfs_size(&file, &size) && size == sizeof(text));
        CHECK(cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(argv[1], "extents"))
    {
        cnor_fs_extent_entry_t invalid[] = {{"a", 0, 20, 0, true}, {"b", 19, 20, 0, true}};
        CHECK(
            !cnor_fs_extent_init(&other_volume, &disk.block, invalid, 2, scratch, sizeof(scratch)));
        invalid[1].offset = 20;
        invalid[1].path = "a";
        CHECK(
            !cnor_fs_extent_init(&other_volume, &disk.block, invalid, 2, scratch, sizeof(scratch)));
        invalid[1].path = "b";
        invalid[1].offset = UINT64_MAX;
        CHECK(
            !cnor_fs_extent_init(&other_volume, &disk.block, invalid, 2, scratch, sizeof(scratch)));
        invalid[1].offset = 20;
        invalid[1].size = 21;
        CHECK(
            !cnor_fs_extent_init(&other_volume, &disk.block, invalid, 2, scratch, sizeof(scratch)));
    }
    else if (!strcmp(argv[1], "listing"))
    {
        cnor_fs_metadata_t metadata;
        cnor_fs_entry_t entry;
        CHECK(cnor_fs_vfs_stat(&vfs, "/ram", &metadata) &&
              metadata.kind == CNOR_FS_KIND_DIRECTORY && metadata.size == 0);
        CHECK(cnor_fs_vfs_stat(&vfs, "/ram/bin", &metadata) &&
              metadata.kind == CNOR_FS_KIND_DIRECTORY && metadata.size == 0);
        CHECK(cnor_fs_vfs_stat(&vfs, "/ram/bin/test", &metadata) &&
              metadata.kind == CNOR_FS_KIND_FILE && metadata.size == 0);
        CHECK(cnor_fs_vfs_stat(&vfs, "/ram/readme", &metadata) &&
              metadata.kind == CNOR_FS_KIND_FILE && metadata.size == 5);
        CHECK(!cnor_fs_vfs_stat(&vfs, "/ram/missing", &metadata));
        CHECK(cnor_fs_vfs_readdir(&vfs, "/ram", 0, &entry) && !strcmp(entry.name, "bin") &&
              entry.length == 3 && entry.metadata.kind == CNOR_FS_KIND_DIRECTORY);
        CHECK(cnor_fs_vfs_readdir(&vfs, "/ram", 1, &entry) && !strcmp(entry.name, "readme") &&
              entry.length == 6 && entry.metadata.kind == CNOR_FS_KIND_FILE &&
              entry.metadata.size == 5);
        CHECK(!cnor_fs_vfs_readdir(&vfs, "/ram", 2, &entry));
        CHECK(cnor_fs_vfs_readdir(&vfs, "/ram/bin", 0, &entry) && !strcmp(entry.name, "test") &&
              entry.length == 4 && entry.metadata.kind == CNOR_FS_KIND_FILE);
        CHECK(!cnor_fs_vfs_readdir(&vfs, "/ram/bin", 1, &entry));
        CHECK(!cnor_fs_vfs_readdir(&vfs, "/ram/readme", 0, &entry));
    }
    else if (!strcmp(argv[1], "arguments"))
    {
        cnor_fs_vfs_t other;
        cnor_fs_vfs_mount_t *other_slots[1];
        cnor_fs_metadata_t metadata;
        cnor_fs_entry_t entry;
        CHECK(!cnor_fs_vfs_init(NULL, other_slots, 1));
        CHECK(!cnor_fs_vfs_init(&other, NULL, 1));
        CHECK(!cnor_fs_vfs_init(&other, other_slots, 0));
        CHECK(!cnor_fs_vfs_init(&other, other_slots, SIZE_MAX / sizeof(*other_slots) + 1u));
        CHECK(!cnor_fs_vfs_mount(NULL, &b, "other", &other_volume.fs));
        CHECK(!cnor_fs_vfs_mount(&vfs, NULL, "other", &other_volume.fs));
        CHECK(!cnor_fs_vfs_mount(&vfs, &b, NULL, &other_volume.fs));
        CHECK(!cnor_fs_vfs_mount(&vfs, &b, "other", NULL));
        cnor_fs_t incomplete = volume.fs;
        incomplete.open = NULL;
        CHECK(!cnor_fs_vfs_mount(&vfs, &b, "incomplete", &incomplete));
        incomplete = volume.fs;
        incomplete.read = NULL;
        CHECK(!cnor_fs_vfs_mount(&vfs, &b, "incomplete", &incomplete));
        incomplete = volume.fs;
        incomplete.size = NULL;
        CHECK(!cnor_fs_vfs_mount(&vfs, &b, "incomplete", &incomplete));
        incomplete = volume.fs;
        incomplete.close = NULL;
        CHECK(!cnor_fs_vfs_mount(&vfs, &b, "incomplete", &incomplete));
        CHECK(!cnor_fs_vfs_mount(&vfs, &a, "ram", &volume.fs));
        CHECK(!cnor_fs_vfs_unmount(NULL));
        CHECK(!cnor_fs_vfs_open(NULL, "/ram/bin/test", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, NULL, CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, NULL));
        CHECK(!cnor_fs_vfs_open(&vfs, "/ram/bin/test", (cnor_fs_mode_t)0, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/ram/bin/test", (cnor_fs_mode_t)4, &file));
        CHECK(!cnor_fs_vfs_read(NULL, data, 1, &actual) && actual == 99);
        CHECK(!cnor_fs_vfs_write(NULL, text, 1, &actual) && actual == 99);
        CHECK(!cnor_fs_vfs_seek(NULL, 0));
        CHECK(!cnor_fs_vfs_tell(NULL, &size));
        CHECK(!cnor_fs_vfs_size(NULL, &size));
        CHECK(!cnor_fs_vfs_stat(NULL, "/ram", &metadata));
        CHECK(!cnor_fs_vfs_stat(&vfs, NULL, &metadata));
        CHECK(!cnor_fs_vfs_stat(&vfs, "/ram", NULL));
        CHECK(!cnor_fs_vfs_readdir(NULL, "/ram", 0, &entry));
        CHECK(!cnor_fs_vfs_readdir(&vfs, NULL, 0, &entry));
        CHECK(!cnor_fs_vfs_readdir(&vfs, "/ram", 0, NULL));
        CHECK(!cnor_fs_vfs_readdir(&vfs, "/ram", SIZE_MAX, &entry));
        CHECK(!cnor_fs_vfs_close(NULL));
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ_WRITE, &file));
        CHECK(!cnor_fs_vfs_read(&file, NULL, 1, &actual) && actual == 99);
        CHECK(!cnor_fs_vfs_read(&file, data, 1, NULL));
        CHECK(!cnor_fs_vfs_write(&file, NULL, 1, &actual) && actual == 99);
        CHECK(!cnor_fs_vfs_write(&file, text, 1, NULL));
        CHECK(!cnor_fs_vfs_tell(&file, NULL));
        CHECK(!cnor_fs_vfs_size(&file, NULL));
        CHECK(cnor_fs_vfs_read(&file, NULL, 0, &actual) && !actual);
        CHECK(cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(argv[1], "release"))
    {
        cnor_fs_metadata_t metadata;
        lh_u64_t offset = 0;
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, &file));
        CHECK(cnor_fs_vfs_close(&file));
        CHECK(!cnor_fs_vfs_close(&file));
        CHECK(!cnor_fs_vfs_read(&file, data, 1, &actual) && actual == 99);
        CHECK(!cnor_fs_vfs_write(&file, text, 1, &actual) && actual == 99);
        CHECK(!cnor_fs_vfs_seek(&file, 0));
        CHECK(!cnor_fs_vfs_tell(&file, &offset));
        CHECK(!cnor_fs_vfs_size(&file, &size));
        CHECK(cnor_fs_vfs_unmount(&a));
        CHECK(!cnor_fs_vfs_unmount(&a));
        CHECK(!cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_stat(&vfs, "/ram/bin/test", &metadata));
        CHECK(cnor_fs_vfs_mount(&vfs, &a, "ram", &volume.fs));
        CHECK(cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, &file));
        CHECK(cnor_fs_vfs_close(&file));
    }
    else
    {
        return 2;
    }
    CHECK(cnor_fs_vfs_unmount(&a));
    return 0;
}
