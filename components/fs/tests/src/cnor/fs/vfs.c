/**
 * @file
 * @brief Hosted VFS mounting, regular file access and extent validation tests.
 */
#include "cnor/fs/vfs.h"
#include "cnor/fs/vfs/read.h"
#include "cnor/fs/path.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/extent.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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
retry_close(void *context, lh_u32_t file)
{
    cnor_fs_extent_t *volume = context;
    return !fail_close && volume->fs.close(context, file);
}

/**
 * @brief End a test read prematurely after its first short transfer.
 */
static lh_bool_t short_end;

/**
 * @brief Read at most two bytes per call or simulate a premature end.
 * @param[in,out] context Live extent volume.
 * @param[in] file Native cookie.
 * @param[in] offset Byte offset.
 * @param[out] data Destination bytes.
 * @param[in] size Maximum byte count.
 * @param[out] actual Actual count.
 * @return true on successful transfer.
 */
static lh_bool_t
short_read(void *context, lh_u32_t file, lh_u64_t offset, lh_u8_t *data, lh_usize_t size,
           lh_usize_t *actual)
{
    cnor_fs_extent_t *volume = context;
    if (short_end && offset)
    {
        *actual = 0;
        return lh_bool_true;
    }
    return volume->fs.read(context, file, offset, data, size > 2 ? 2 : size, actual);
}

/**
 * @brief Run selected VFS and filesystem tests.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    lh_u8_t media[128], second_media[64], scratch[16], other_scratch[16], data[32];
    memset(media, 0x55, sizeof(media));
    memset(second_media, 0x88, sizeof(second_media));
    const lh_u8_t text[] = {1, 2, 3, 4, 5, 6, 7};
    cnor_fs_ramdisk_t disk, other_disk;
    lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), 16, true));
    lh_test_require(
        test, cnor_fs_ramdisk_init(&other_disk, second_media, sizeof(second_media), 16, false));
    cnor_fs_extent_entry_t entries[] = {{"bin/test", 3, 32, 0, true}, {"readme", 40, 16, 5, false}};
    cnor_fs_extent_entry_t other_entry = {"bin/test", 0, 16, 5, false};
    cnor_fs_extent_t volume, other_volume;
    lh_test_require(
        test, cnor_fs_extent_init(&volume, &disk.block, entries, 2, scratch, sizeof(scratch)));
    lh_test_require(test, cnor_fs_extent_init(&other_volume, &other_disk.block, &other_entry, 1,
                                              other_scratch, sizeof(other_scratch)));
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t *slots[2], a = {0}, b = {0};
    cnor_fs_vfs_file_t file = {0}, peer = {0};
    lh_test_require(test, cnor_fs_vfs_init(&vfs, slots, 2));
    lh_test_require(test, cnor_fs_vfs_mount(&vfs, &a, "ram", &volume.fs));
    lh_usize_t actual = 99;
    lh_u64_t size = 0;
    if (!strcmp(selected, "read_write"))
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ_WRITE, &file));
        lh_test_require(test, cnor_fs_vfs_write(&file, text, sizeof(text), &actual) &&
                                  actual == sizeof(text));
        lh_test_require(test, cnor_fs_vfs_size(&file, &size) && size == sizeof(text));
        lh_test_require(test, cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && !actual);
        lh_test_require(test, cnor_fs_vfs_seek(&file, 0));
        lh_test_require(test, cnor_fs_vfs_read(&file, data, sizeof(data), &actual) &&
                                  actual == sizeof(text));
        lh_test_require(test,
                        !memcmp(text, data, sizeof(text)) && media[2] == 0x55 && media[10] == 0x55);
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "read_all"))
    {
        lh_test_require(test, cnor_fs_vfs_unmount(&a));
        cnor_fs_t provider = volume.fs;
        provider.read = short_read;
        short_end = lh_bool_false;
        lh_test_require(test, cnor_fs_vfs_mount(&vfs, &a, "ram", &provider));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ_WRITE, &file));
        lh_test_require(test, cnor_fs_vfs_read_all(&file, data, sizeof(data), &actual) ==
                                      CNOR_FS_VFS_READ_INVALID &&
                                  actual == 99);
        lh_test_require(test, cnor_fs_vfs_write(&file, text, sizeof(text), &actual));
        actual = 99;
        lh_test_require(test,
                        cnor_fs_vfs_read_all(&file, data, 1, &actual) == CNOR_FS_VFS_READ_INVALID &&
                            actual == 99);
        lh_test_require(test, cnor_fs_vfs_read_all(&file, data, sizeof(data), &actual) ==
                                      CNOR_FS_VFS_READ_OK &&
                                  actual == sizeof(text));
        lh_test_require(test, !memcmp(text, data, sizeof(text)));
        lh_test_require(test, cnor_fs_vfs_tell(&file, &size) && size == sizeof(text));
        short_end = lh_bool_true;
        actual = 99;
        lh_test_require(test, cnor_fs_vfs_read_all(&file, data, sizeof(data), &actual) ==
                                      CNOR_FS_VFS_READ_FAILED &&
                                  actual == 99);
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "mounts"))
    {
        lh_test_require(test, !cnor_fs_vfs_mount(&vfs, &b, "ram", &other_volume.fs));
        lh_test_require(test, !cnor_fs_vfs_mount(&vfs, &b, "bad/path", &other_volume.fs));
        lh_test_require(test, cnor_fs_vfs_mount(&vfs, &b, "other", &other_volume.fs));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/other/bin/test", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_read(&file, data, 5, &actual) && actual == 5 &&
                                  data[0] == 0x88);
        lh_test_require(test, !cnor_fs_vfs_unmount(&b));
        lh_test_require(test, cnor_fs_vfs_unmount(&a));
        lh_test_require(test, cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&b));
        return;
    }
    else if (!strcmp(selected, "paths"))
    {
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "ram/bin/test", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ram", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ram/bin/../test", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ram//bin/test", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ram/bin/test/", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ram/bin/./test", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ram/bin/missing", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/rama/bin/test", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_path_valid("bin\\test"));
    }
    else if (!strcmp(selected, "permissions"))
    {
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ram/readme", CNOR_FS_WRITE, &file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/readme", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_write(&file, text, 1, &actual) && actual == 99);
        lh_test_require(test, cnor_fs_vfs_close(&file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_WRITE, &file));
        lh_test_require(test, !cnor_fs_vfs_read(&file, data, 1, &actual) && actual == 99);
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "lifetime"))
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ_WRITE, &file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, &peer));
        lh_test_require(test, !cnor_fs_vfs_unmount(&a));
        cnor_fs_vfs_file_t copied = file;
        lh_test_require(test, !cnor_fs_vfs_close(&copied) &&
                                  !cnor_fs_vfs_read(&copied, data, 1, &actual));
        lh_test_require(test, cnor_fs_vfs_write(&file, text, sizeof(text), &actual));
        lh_test_require(test, cnor_fs_vfs_read(&peer, data, 1, &actual) && actual == 1 &&
                                  data[0] == text[0]);
        lh_test_require(test, cnor_fs_vfs_close(&file) && !cnor_fs_vfs_unmount(&a));
        lh_test_require(test, cnor_fs_vfs_close(&peer) && cnor_fs_vfs_unmount(&a));
        return;
    }
    else if (!strcmp(selected, "close_retry"))
    {
        lh_test_require(test, cnor_fs_vfs_unmount(&a));
        cnor_fs_t provider = volume.fs;
        provider.close = retry_close;
        lh_test_require(test, cnor_fs_vfs_mount(&vfs, &a, "ram", &provider));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, &file));
        fail_close = true;
        lh_test_require(test, !cnor_fs_vfs_close(&file) && !cnor_fs_vfs_unmount(&a));
        lh_test_require(test, cnor_fs_vfs_size(&file, &size) && size == 0);
        fail_close = false;
        lh_test_require(test, cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&a));
        return;
    }
    else if (!strcmp(selected, "bounds"))
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ_WRITE, &file));
        lh_test_require(test, cnor_fs_vfs_seek(&file, 1));
        lh_test_require(test, !cnor_fs_vfs_write(&file, text, 1, &actual) && actual == 99);
        lh_test_require(test, cnor_fs_vfs_seek(&file, 0));
        lh_test_require(test, cnor_fs_vfs_write(&file, text, sizeof(text), &actual));
        lh_test_require(test, cnor_fs_vfs_seek(&file, UINT64_MAX));
        lh_test_require(test, !cnor_fs_vfs_write(&file, text, 1, &actual));
        lh_test_require(test, cnor_fs_vfs_seek(&file, 5));
        lh_test_require(test, !cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
        lh_test_require(test, cnor_fs_vfs_size(&file, &size) && size == sizeof(text));
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "extents"))
    {
        cnor_fs_extent_entry_t invalid[] = {{"a", 0, 20, 0, true}, {"b", 19, 20, 0, true}};
        lh_test_require(test, !cnor_fs_extent_init(&other_volume, &disk.block, invalid, 2, scratch,
                                                   sizeof(scratch)));
        invalid[1].offset = 20;
        invalid[1].path = "a";
        lh_test_require(test, !cnor_fs_extent_init(&other_volume, &disk.block, invalid, 2, scratch,
                                                   sizeof(scratch)));
        invalid[1].path = "b";
        invalid[1].offset = UINT64_MAX;
        lh_test_require(test, !cnor_fs_extent_init(&other_volume, &disk.block, invalid, 2, scratch,
                                                   sizeof(scratch)));
        invalid[1].offset = 20;
        invalid[1].size = 21;
        lh_test_require(test, !cnor_fs_extent_init(&other_volume, &disk.block, invalid, 2, scratch,
                                                   sizeof(scratch)));
    }
    else if (!strcmp(selected, "listing"))
    {
        cnor_fs_metadata_t metadata;
        cnor_fs_entry_t entry;
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ram", &metadata) &&
                                  metadata.kind == CNOR_FS_KIND_DIRECTORY && metadata.size == 0);
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ram/bin", &metadata) &&
                                  metadata.kind == CNOR_FS_KIND_DIRECTORY && metadata.size == 0);
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ram/bin/test", &metadata) &&
                                  metadata.kind == CNOR_FS_KIND_FILE && metadata.size == 0);
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/ram/readme", &metadata) &&
                                  metadata.kind == CNOR_FS_KIND_FILE && metadata.size == 5);
        lh_test_require(test, !cnor_fs_vfs_stat(&vfs, "/ram/missing", &metadata));
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ram", 0, &entry) &&
                                  !strcmp(entry.name, "bin") && entry.length == 3 &&
                                  entry.metadata.kind == CNOR_FS_KIND_DIRECTORY);
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ram", 1, &entry) &&
                                  !strcmp(entry.name, "readme") && entry.length == 6 &&
                                  entry.metadata.kind == CNOR_FS_KIND_FILE &&
                                  entry.metadata.size == 5);
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ram", 2, &entry));
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/ram/bin", 0, &entry) &&
                                  !strcmp(entry.name, "test") && entry.length == 4 &&
                                  entry.metadata.kind == CNOR_FS_KIND_FILE);
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ram/bin", 1, &entry));
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ram/readme", 0, &entry));
    }
    else if (!strcmp(selected, "arguments"))
    {
        cnor_fs_vfs_t other;
        cnor_fs_vfs_mount_t *other_slots[1];
        cnor_fs_metadata_t metadata;
        cnor_fs_entry_t entry;
        lh_test_require(test, !cnor_fs_vfs_init(NULL, other_slots, 1));
        lh_test_require(test, !cnor_fs_vfs_init(&other, NULL, 1));
        lh_test_require(test, !cnor_fs_vfs_init(&other, other_slots, 0));
        lh_test_require(
            test, !cnor_fs_vfs_init(&other, other_slots, SIZE_MAX / sizeof(*other_slots) + 1u));
        lh_test_require(test, !cnor_fs_vfs_mount(NULL, &b, "other", &other_volume.fs));
        lh_test_require(test, !cnor_fs_vfs_mount(&vfs, NULL, "other", &other_volume.fs));
        lh_test_require(test, !cnor_fs_vfs_mount(&vfs, &b, NULL, &other_volume.fs));
        lh_test_require(test, !cnor_fs_vfs_mount(&vfs, &b, "other", NULL));
        cnor_fs_t incomplete = volume.fs;
        incomplete.open = NULL;
        lh_test_require(test, !cnor_fs_vfs_mount(&vfs, &b, "incomplete", &incomplete));
        incomplete = volume.fs;
        incomplete.read = NULL;
        lh_test_require(test, !cnor_fs_vfs_mount(&vfs, &b, "incomplete", &incomplete));
        incomplete = volume.fs;
        incomplete.size = NULL;
        lh_test_require(test, !cnor_fs_vfs_mount(&vfs, &b, "incomplete", &incomplete));
        incomplete = volume.fs;
        incomplete.close = NULL;
        lh_test_require(test, !cnor_fs_vfs_mount(&vfs, &b, "incomplete", &incomplete));
        lh_test_require(test, !cnor_fs_vfs_mount(&vfs, &a, "ram", &volume.fs));
        lh_test_require(test, !cnor_fs_vfs_unmount(NULL));
        lh_test_require(test, !cnor_fs_vfs_open(NULL, "/ram/bin/test", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, NULL, CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, NULL));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ram/bin/test", (cnor_fs_mode_t)0, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ram/bin/test", (cnor_fs_mode_t)4, &file));
        lh_test_require(test, !cnor_fs_vfs_read(NULL, data, 1, &actual) && actual == 99);
        lh_test_require(test, !cnor_fs_vfs_write(NULL, text, 1, &actual) && actual == 99);
        lh_test_require(test, !cnor_fs_vfs_seek(NULL, 0));
        lh_test_require(test, !cnor_fs_vfs_tell(NULL, &size));
        lh_test_require(test, !cnor_fs_vfs_size(NULL, &size));
        lh_test_require(test, !cnor_fs_vfs_stat(NULL, "/ram", &metadata));
        lh_test_require(test, !cnor_fs_vfs_stat(&vfs, NULL, &metadata));
        lh_test_require(test, !cnor_fs_vfs_stat(&vfs, "/ram", NULL));
        lh_test_require(test, !cnor_fs_vfs_readdir(NULL, "/ram", 0, &entry));
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, NULL, 0, &entry));
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ram", 0, NULL));
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/ram", SIZE_MAX, &entry));
        lh_test_require(test, !cnor_fs_vfs_close(NULL));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ_WRITE, &file));
        lh_test_require(test, !cnor_fs_vfs_read(&file, NULL, 1, &actual) && actual == 99);
        lh_test_require(test, !cnor_fs_vfs_read(&file, data, 1, NULL));
        lh_test_require(test, !cnor_fs_vfs_write(&file, NULL, 1, &actual) && actual == 99);
        lh_test_require(test, !cnor_fs_vfs_write(&file, text, 1, NULL));
        lh_test_require(test, !cnor_fs_vfs_tell(&file, NULL));
        lh_test_require(test, !cnor_fs_vfs_size(&file, NULL));
        lh_test_require(test, cnor_fs_vfs_read(&file, NULL, 0, &actual) && !actual);
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "release"))
    {
        cnor_fs_metadata_t metadata;
        lh_u64_t offset = 0;
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_close(&file));
        lh_test_require(test, !cnor_fs_vfs_close(&file));
        lh_test_require(test, !cnor_fs_vfs_read(&file, data, 1, &actual) && actual == 99);
        lh_test_require(test, !cnor_fs_vfs_write(&file, text, 1, &actual) && actual == 99);
        lh_test_require(test, !cnor_fs_vfs_seek(&file, 0));
        lh_test_require(test, !cnor_fs_vfs_tell(&file, &offset));
        lh_test_require(test, !cnor_fs_vfs_size(&file, &size));
        lh_test_require(test, cnor_fs_vfs_unmount(&a));
        lh_test_require(test, !cnor_fs_vfs_unmount(&a));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_stat(&vfs, "/ram/bin/test", &metadata));
        lh_test_require(test, cnor_fs_vfs_mount(&vfs, &a, "ram", &volume.fs));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/ram/bin/test", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    lh_test_require(test, cnor_fs_vfs_unmount(&a));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.vfs", "read_write", run_case),
    lh_test_entry_initializer("fs.vfs", "read_all", run_case),
    lh_test_entry_initializer("fs.vfs", "mounts", run_case),
    lh_test_entry_initializer("fs.vfs", "paths", run_case),
    lh_test_entry_initializer("fs.vfs", "permissions", run_case),
    lh_test_entry_initializer("fs.vfs", "lifetime", run_case),
    lh_test_entry_initializer("fs.vfs", "bounds", run_case),
    lh_test_entry_initializer("fs.vfs", "extents", run_case),
    lh_test_entry_initializer("fs.vfs", "close_retry", run_case),
    lh_test_entry_initializer("fs.vfs", "listing", run_case),
    lh_test_entry_initializer("fs.vfs", "arguments", run_case),
    lh_test_entry_initializer("fs.vfs", "release", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
