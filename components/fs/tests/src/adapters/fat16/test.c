/**
 * @file
 * @brief Hosted FAT16 geometry, fragmented read and corruption tests.
 */
#include "cnor/fs/fat16.h"
#include "cnor/fs/fat16/format.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/vfs.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Filesystem sector size in the deterministic test image.
 */
#ifndef TEST_SECTOR
#    define TEST_SECTOR 512u
#endif /* TEST_SECTOR */
/**
 * @brief Number of sectors available to the test volume.
 */
#ifndef TEST_SECTORS
#    define TEST_SECTORS 5000u
#endif /* TEST_SECTORS */
/**
 * @brief Number of sectors per allocation table.
 */
#ifndef TEST_FAT_SECTORS
#    define TEST_FAT_SECTORS 20u
#endif /* TEST_FAT_SECTORS */
/**
 * @brief Fixed root offset in the test volume.
 */
#ifndef TEST_ROOT
#    define TEST_ROOT ((1u + 2u * TEST_FAT_SECTORS) * TEST_SECTOR)
#endif /* TEST_ROOT */
/**
 * @brief Data region begins after one root sector.
 */
#ifndef TEST_DATA
#    define TEST_DATA (TEST_ROOT + TEST_SECTOR)
#endif /* TEST_DATA */
/**
 * @brief Nonzero byte offset of the test partition.
 */
#ifndef TEST_BASE
#    define TEST_BASE TEST_SECTOR
#endif /* TEST_BASE */
/**
 * @brief Backing media, including one sector before the volume.
 */
static lh_u8_t media[(TEST_SECTORS + 1u) * TEST_SECTOR];

/**
 * @brief Encode a little-endian fixture word.
 * @param[out] data Destination bytes.
 * @param[in] value Fixture value.
 */
static void
put16(lh_u8_t *data, lh_u16_t value)
{
    data[0] = (lh_u8_t)value;
    data[1] = (lh_u8_t)(value >> 8u);
}

/**
 * @brief Encode a little-endian fixture double word.
 * @param[out] data Destination bytes.
 * @param[in] value Fixture value.
 */
static void
put32(lh_u8_t *data, lh_u32_t value)
{
    put16(data, (lh_u16_t)value);
    put16(data + 2, (lh_u16_t)(value >> 16u));
}

/**
 * @brief Return a data cluster within the test fixture.
 * @param[in] boot Beginning of the volume.
 * @param[in] cluster Data cluster number.
 * @return Pointer to the test cluster.
 */
static lh_u8_t *
cluster_data(lh_u8_t *boot, unsigned cluster)
{
    return boot + TEST_DATA + (cluster - 2u) * TEST_SECTOR;
}

/**
 * @brief Set both copies of a fixture allocation entry.
 * @param[in,out] boot Beginning of the volume.
 * @param[in] cluster Entry number.
 * @param[in] value Next cluster or marker.
 */
static void
fat_entry(lh_u8_t *boot, unsigned cluster, lh_u16_t value)
{
    put16(boot + TEST_SECTOR + cluster * 2u, value);
    put16(boot + (1u + TEST_FAT_SECTORS) * TEST_SECTOR + cluster * 2u, value);
}

/**
 * @brief Construct a short directory entry.
 * @param[out] entry Zeroed fixture directory storage.
 * @param[in] name Eleven padded bytes.
 * @param[in] attr Fixture attributes.
 * @param[in] first First cluster number.
 * @param[in] size File length in bytes.
 */
static void
dir_entry(lh_u8_t *entry, const char *name, lh_u8_t attr, lh_u16_t first, lh_u32_t size)
{
    memcpy(entry, name, 11);
    entry[11] = attr;
    put16(entry + 26, first);
    put32(entry + 28, size);
}

/**
 * @brief Make an independently specified FAT16 partition with a fragmented file.
 * @param[out] boot Writable test volume.
 */
static void
fixture(lh_u8_t *boot)
{
    memset(boot, 0, TEST_SECTORS * TEST_SECTOR);
    put16(boot + 11, TEST_SECTOR);
    boot[13] = 1;
    put16(boot + 14, 1);
    boot[16] = 2;
    put16(boot + 17, 16);
    put16(boot + 19, TEST_SECTORS);
    boot[21] = 0xf8;
    put16(boot + 22, TEST_FAT_SECTORS);
    put16(boot + 510, 0xaa55);
    fat_entry(boot, 0, 0xfff8);
    fat_entry(boot, 1, 0xffff);
    fat_entry(boot, 2, 7);
    fat_entry(boot, 7, 0xffff);
    fat_entry(boot, 9, 10);
    fat_entry(boot, 10, 0xffff);
    fat_entry(boot, 4, 5);
    fat_entry(boot, 5, 0xffff);
    dir_entry(boot + TEST_ROOT, "VOLUME     ", 0x08, 0, 0);
    dir_entry(boot + TEST_ROOT + 32, "BIN        ", 0x10, 4, 0);
    dir_entry(boot + TEST_ROOT + 64, "EMPTY   TXT", 0x20, 0, 0);
    dir_entry(boot + TEST_ROOT + 96, "ROOT    TXT", 0x20, 9, 700);
    lh_u8_t *directory = cluster_data(boot, 4);
    for (unsigned i = 0; i < TEST_SECTOR; i += 32)
    {
        directory[i] = 0xe5;
    }
    directory = cluster_data(boot, 5);
    dir_entry(directory, "FRAG    TXT", 0x0f, 0, 0);
    dir_entry(directory + 32, "FRAG    TXT", 0x20, 2, 700);
    memset(cluster_data(boot, 2), 0x31, TEST_SECTOR);
    memset(cluster_data(boot, 7), 0x72, TEST_SECTOR);
    memset(cluster_data(boot, 9), 0x31, TEST_SECTOR);
    memset(cluster_data(boot, 10), 0x72, TEST_SECTOR);
}

/**
 * @brief Original RAM disk reader under the injected failure wrapper.
 */
static cnor_fs_block_read_fn_t original_read;
/**
 * @brief Logical block at which reads must fail, or maximum when disabled.
 */
static lh_u64_t failed_block = UINT64_MAX;

/**
 * @brief Simulate an unreadable block without changing the backing media.
 * @param[in,out] context Live RAM disk.
 * @param[in] first Requested first block.
 * @param[in] count Number of complete blocks.
 * @param[out] data Writable transfer buffer.
 * @return true when the range does not include the injected failure.
 */
static lh_bool_t
fault_read(void *context, lh_u64_t first, lh_usize_t count, lh_u8_t *data)
{
    if (failed_block >= first && failed_block - first < count)
    {
        return false;
    }
    return original_read(context, first, count, data);
}

/**
 * @brief Run the selected deterministic FAT16 regression test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    lh_u8_t *boot = media + TEST_BASE;
    fixture(boot);
    cnor_fs_ramdisk_t disk;
    lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), TEST_SECTOR, true));
    original_read = disk.block.read;
    disk.block.read = fault_read;
    cnor_fs_fat16_t volume;
    cnor_fs_fat16_slot_t slots[2];
    lh_u8_t scratch[TEST_SECTOR], data[800];
    lh_u64_t length = TEST_SECTORS * TEST_SECTOR;
    if (!strcmp(selected, "geometry"))
    {
        lh_test_require(test, !cnor_fs_fat16_init(&volume, &disk.block, UINT64_MAX, length, slots,
                                                  2, scratch, sizeof(scratch)));
        lh_test_require(test, !cnor_fs_fat16_init(&volume, &disk.block, TEST_BASE, length - 1,
                                                  slots, 2, scratch, sizeof(scratch)));
        lh_test_require(test, !cnor_fs_fat16_init(&volume, &disk.block, TEST_BASE, length, slots, 0,
                                                  scratch, sizeof(scratch)));
        lh_test_require(test, !cnor_fs_fat16_init(&volume, &disk.block, TEST_BASE, length, slots, 2,
                                                  scratch, sizeof(scratch) - 1));
        boot[510] = 0;
        lh_test_require(test, !cnor_fs_fat16_init(&volume, &disk.block, TEST_BASE, length, slots, 2,
                                                  scratch, sizeof(scratch)));
        fixture(boot);
        boot[13] = 3;
        lh_test_require(test, !cnor_fs_fat16_init(&volume, &disk.block, TEST_BASE, length, slots, 2,
                                                  scratch, sizeof(scratch)));
        fixture(boot);
        put16(boot + 19, 4000);
        lh_test_require(test, !cnor_fs_fat16_init(&volume, &disk.block, TEST_BASE, length, slots, 2,
                                                  scratch, sizeof(scratch)));
        fixture(boot);
        put16(boot + 22, 1);
        lh_test_require(test, !cnor_fs_fat16_init(&volume, &disk.block, TEST_BASE, length, slots, 2,
                                                  scratch, sizeof(scratch)));
        fixture(boot);
        put16(boot + 17, 0);
        lh_test_require(test, !cnor_fs_fat16_init(&volume, &disk.block, TEST_BASE, length, slots, 2,
                                                  scratch, sizeof(scratch)));
        fixture(boot);
        put16(boot + 19, 0);
        put32(boot + 32, TEST_SECTORS);
        lh_test_require(test, cnor_fs_fat16_init(&volume, &disk.block, TEST_BASE, length, slots, 2,
                                                 scratch, sizeof(scratch)));
        lh_test_require(test, volume.geometry.clusters >= CNOR_FS_FAT16_CLUSTERS_MIN &&
                                  volume.geometry.root == TEST_ROOT);
        return;
    }
    if (!strcmp(selected, "short_chain"))
    {
        fat_entry(boot, 2, 0xffff);
    }
    else if (!strcmp(selected, "long_chain"))
    {
        fat_entry(boot, 7, 8);
        fat_entry(boot, 8, 0xffff);
    }
    else if (!strcmp(selected, "cycle"))
    {
        fat_entry(boot, 7, 2);
    }
    else if (!strcmp(selected, "directory_cycle"))
    {
        fat_entry(boot, 5, 4);
    }
    else if (!strcmp(selected, "bad_cluster"))
    {
        fat_entry(boot, 2, 0xfff7);
    }
    else if (!strcmp(selected, "outside"))
    {
        fat_entry(boot, 2, 6000);
    }
    else if (!strcmp(selected, "mirror"))
    {
        put16(boot + (1u + TEST_FAT_SECTORS) * TEST_SECTOR + 4, 8);
    }
    else if (!strcmp(selected, "duplicate"))
    {
        dir_entry(cluster_data(boot, 5) + 64, "FRAG    TXT", 0x20, 2, 700);
    }
    lh_test_require(test, cnor_fs_fat16_init(&volume, &disk.block, TEST_BASE, length, slots, 2,
                                             scratch, sizeof(scratch)));
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount = {0}, *mounts[1];
    cnor_fs_vfs_file_t file = {0}, second = {0}, third = {0};
    lh_test_require(test, cnor_fs_vfs_init(&vfs, mounts, 1));
    lh_test_require(test, cnor_fs_vfs_mount(&vfs, &mount, "fat", &volume.fs));
    lh_usize_t actual = 999;
    lh_u64_t bytes;
    if (!strcmp(selected, "fragment"))
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/fat/bin/frag.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_size(&file, &bytes) && bytes == 700);
        lh_test_require(test, cnor_fs_vfs_seek(&file, 500));
        lh_test_require(test,
                        cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 200);
        for (lh_usize_t i = 0; i < actual; ++i)
        {
            lh_test_require(test, data[i] == (i < 12 ? 0x31 : 0x72));
        }
        lh_test_require(test, cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 0);
        lh_test_require(test, cnor_fs_vfs_seek(&file, UINT64_MAX));
        lh_test_require(test, !cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 0);
        lh_test_require(test, cnor_fs_vfs_seek(&file, 900));
        lh_test_require(test, cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 0);
        lh_test_require(test, cnor_fs_vfs_seek(&file, 0));
        lh_test_require(test,
                        cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 700);
        lh_test_require(test, data[511] == 0x31 && data[512] == 0x72 && data[699] == 0x72);
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "io_failure"))
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/fat/bin/frag.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_seek(&file, 500));
        failed_block = (TEST_BASE + TEST_DATA) / TEST_SECTOR + (7u - 2u);
        lh_test_require(test,
                        !cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 999);
        lh_test_require(test, cnor_fs_vfs_tell(&file, &bytes) && bytes == 500);
        failed_block = UINT64_MAX;
        lh_test_require(test,
                        cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 200);
        lh_test_require(test, data[11] == 0x31 && data[12] == 0x72);
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "empty"))
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/fat/empty.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_size(&file, &bytes) && bytes == 0);
        lh_test_require(test, cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 0);
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "slots"))
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/fat/root.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/fat/root.txt", CNOR_FS_READ, &second));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/fat/empty.txt", CNOR_FS_READ, &third));
        lh_test_require(test, !cnor_fs_vfs_unmount(&mount));
        lh_test_require(test, cnor_fs_vfs_read(&file, data, 500, &actual) && actual == 500);
        lh_test_require(test, cnor_fs_vfs_read(&second, data, 1, &actual) && actual == 1 &&
                                  data[0] == 0x31);
        lh_test_require(test, cnor_fs_vfs_close(&file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/fat/empty.txt", CNOR_FS_READ, &third));
        lh_test_require(test, cnor_fs_vfs_close(&third) && cnor_fs_vfs_close(&second));
    }
    else if (!strcmp(selected, "paths"))
    {
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/fat/bin", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/fat/root.txt/other", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/fat/bin/../root.txt", CNOR_FS_READ, &file));
        lh_test_require(
            test, !cnor_fs_vfs_open(&vfs, "/fat/bin/verylongfilename.txt", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/fat/bin/frag..txt", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/fat/bin/frag.", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/fat/bin/frag?.txt", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/fat/volume", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/fat/root.txt", CNOR_FS_WRITE, &file));
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/fat/root.txt", CNOR_FS_READ_WRITE, &file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/fat/RoOt.TxT", CNOR_FS_READ, &file));
        lh_test_require(test, !cnor_fs_vfs_write(&file, data, 1, &actual) && actual == 999);
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(selected, "listing"))
    {
        cnor_fs_metadata_t metadata;
        cnor_fs_entry_t entry;
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/fat", &metadata) &&
                                  metadata.kind == CNOR_FS_KIND_DIRECTORY && metadata.size == 0);
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/fat/bin", &metadata) &&
                                  metadata.kind == CNOR_FS_KIND_DIRECTORY && metadata.size == 0);
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/fat/root.txt", &metadata) &&
                                  metadata.kind == CNOR_FS_KIND_FILE && metadata.size == 700);
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/fat/empty.txt", &metadata) &&
                                  metadata.kind == CNOR_FS_KIND_FILE && metadata.size == 0);
        lh_test_require(test, !cnor_fs_vfs_stat(&vfs, "/fat/missing.txt", &metadata));
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/fat", 0, &entry) &&
                                  !strcmp(entry.name, "BIN") && entry.length == 3 &&
                                  entry.metadata.kind == CNOR_FS_KIND_DIRECTORY);
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/fat", 1, &entry) &&
                                  !strcmp(entry.name, "EMPTY.TXT") && entry.length == 9 &&
                                  entry.metadata.kind == CNOR_FS_KIND_FILE &&
                                  entry.metadata.size == 0);
        lh_test_require(
            test, cnor_fs_vfs_readdir(&vfs, "/fat", 2, &entry) && !strcmp(entry.name, "ROOT.TXT") &&
                      entry.metadata.kind == CNOR_FS_KIND_FILE && entry.metadata.size == 700);
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/fat", 3, &entry));
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/fat/bin", 0, &entry) &&
                                  !strcmp(entry.name, "FRAG.TXT") &&
                                  entry.metadata.kind == CNOR_FS_KIND_FILE &&
                                  entry.metadata.size == 700);
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/fat/bin", 1, &entry));
        lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/fat/root.txt", 0, &entry));
    }
    else
    {
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/fat/bin/frag.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/fat/empty.txt", CNOR_FS_READ, &file));
        lh_test_require(test, cnor_fs_vfs_close(&file));
    }
    lh_test_require(test, cnor_fs_vfs_unmount(&mount));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.fat16", "geometry", run_case),
    lh_test_entry_initializer("fs.fat16", "fragment", run_case),
    lh_test_entry_initializer("fs.fat16", "io_failure", run_case),
    lh_test_entry_initializer("fs.fat16", "empty", run_case),
    lh_test_entry_initializer("fs.fat16", "slots", run_case),
    lh_test_entry_initializer("fs.fat16", "paths", run_case),
    lh_test_entry_initializer("fs.fat16", "listing", run_case),
    lh_test_entry_initializer("fs.fat16", "short_chain", run_case),
    lh_test_entry_initializer("fs.fat16", "long_chain", run_case),
    lh_test_entry_initializer("fs.fat16", "cycle", run_case),
    lh_test_entry_initializer("fs.fat16", "directory_cycle", run_case),
    lh_test_entry_initializer("fs.fat16", "bad_cluster", run_case),
    lh_test_entry_initializer("fs.fat16", "outside", run_case),
    lh_test_entry_initializer("fs.fat16", "mirror", run_case),
    lh_test_entry_initializer("fs.fat16", "duplicate", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
