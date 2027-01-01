/**
 * @file
 * @brief Verify bounded FAT overwrites on fragmented FAT16 and FAT32 media.
 */
#include "cnor/fs/fat/write.h"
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
 * @brief Fixture sector size.
 */
#ifndef SECTOR
#    define SECTOR 512u
#endif /* SECTOR */
/**
 * @brief Larger logical block size and partition offset.
 */
#ifndef BASE
#    define BASE 4096u
#endif /* BASE */
/**
 * @brief FAT32 volume sectors, sufficient for more than 65525 clusters.
 */
#ifndef WIDE_SECTORS
#    define WIDE_SECTORS 67072u
#endif /* WIDE_SECTORS */
/**
 * @brief FAT16 volume sectors.
 */
#ifndef SMALL_SECTORS
#    define SMALL_SECTORS 5000u
#endif /* SMALL_SECTORS */
/**
 * @brief Fixture medium plus guard blocks on both sides.
 */
static lh_u8_t media[BASE + WIDE_SECTORS * SECTOR + BASE];
/**
 * @brief Independent expected medium for whole-image comparison.
 */
static lh_u8_t expected[sizeof(media)];
/**
 * @brief Number of attempted write callbacks.
 */
static unsigned writes;
/**
 * @brief Number of attempted flush callbacks.
 */
static unsigned flushes;
/**
 * @brief One-based write call to fail, zero when inactive.
 */
static unsigned fail_write;
/**
 * @brief Whether to fail a flush.
 */
static lh_bool_t fail_flush;
/**
 * @brief Underlying RAM disk writer.
 */
static cnor_fs_block_write_fn_t original_write;
/**
 * @brief First FAT table offset.
 */
static lh_usize_t fat_offset;
/**
 * @brief Each FAT table length.
 */
static lh_usize_t fat_bytes;
/**
 * @brief First data region offset.
 */
static lh_usize_t data_offset;
/**
 * @brief First cluster of the writable fragmented file.
 */
#ifndef FIRST_CLUSTER
#    define FIRST_CLUSTER 3u
#endif /* FIRST_CLUSTER */
/**
 * @brief Last cluster of the writable fragmented file.
 */
static lh_u32_t last_cluster;
/**
 * @brief Fixture volume variant.
 */
static lh_bool_t wide;

/**
 * @brief Encode a test word.
 * @param[out] data Destination.
 * @param[in] value Fixture value.
 */
static void
put16(lh_u8_t *data, lh_u16_t value)
{
    data[0] = (lh_u8_t)value;
    data[1] = (lh_u8_t)(value >> 8u);
}

/**
 * @brief Encode a test double word.
 * @param[out] data Destination.
 * @param[in] value Fixture value.
 */
static void
put32(lh_u8_t *data, lh_u32_t value)
{
    put16(data, (lh_u16_t)value);
    put16(data + 2, (lh_u16_t)(value >> 16u));
}

/**
 * @brief Set a single allocation table entry.
 * @param[in] copy Index of the table.
 * @param[in] cluster Cluster number.
 * @param[in] value Fixture successor.
 */
static void
fat_copy(unsigned copy, lh_u32_t cluster, lh_u32_t value)
{
    lh_u8_t *entry = media + BASE + fat_offset + copy * fat_bytes + cluster * (wide ? 4u : 2u);
    if (wide)
    {
        put32(entry, value);
    }
    else
    {
        put16(entry, (lh_u16_t)value);
    }
}

/**
 * @brief Set both mirrored allocation entries.
 * @param[in] cluster Cluster number.
 * @param[in] value Fixture successor.
 */
static void
fat_entry(lh_u32_t cluster, lh_u32_t value)
{
    fat_copy(0, cluster, value);
    fat_copy(1, cluster, value);
}

/**
 * @brief Locate data cluster bytes.
 * @param[in] cluster Cluster number.
 * @return Byte offset in complete medium.
 */
static lh_usize_t
cluster_offset(lh_u32_t cluster)
{
    return BASE + data_offset + (cluster - 2u) * SECTOR;
}

/**
 * @brief Construct a fixture directory record.
 * @param[out] entry Fixture destination.
 * @param[in] name Eleven padded bytes.
 * @param[in] attr File attributes.
 * @param[in] cluster First cluster.
 * @param[in] size File length.
 */
static void
directory_entry(lh_u8_t *entry, const char *name, lh_u8_t attr, lh_u32_t cluster, lh_u32_t size)
{
    memcpy(entry, name, 11);
    entry[11] = attr;
    put16(entry + 20, (lh_u16_t)(cluster >> 16u));
    put16(entry + 26, (lh_u16_t)cluster);
    put32(entry + 28, size);
}

/**
 * @brief Construct a fragmented regular file, a read-only file and an empty file.
 * @param[in] sectors Volume extent in sectors.
 */
static void
fixture(lh_u32_t sectors)
{
    memset(media, 0x9b, sizeof(media));
    lh_u8_t *boot = media + BASE;
    memset(boot, 0, (lh_usize_t)sectors * SECTOR);
    lh_u16_t reserved = wide ? 32u : 1u;
    lh_u16_t fat_sectors = wide ? 520u : 20u;
    lh_u32_t end = wide ? 0x0fffffffu : 0xffffu;
    fat_offset = (lh_usize_t)reserved * SECTOR;
    fat_bytes = (lh_usize_t)fat_sectors * SECTOR;
    data_offset = fat_offset + fat_bytes * 2u + (wide ? 0u : SECTOR);
    last_cluster = wide ? 65539u : 11u;
    put16(boot + 11, SECTOR);
    boot[13] = 1u;
    put16(boot + 14, reserved);
    boot[16] = 2u;
    boot[21] = 0xf8u;
    if (wide)
    {
        put32(boot + 32, sectors);
        put32(boot + 36, fat_sectors);
        put32(boot + 44, 2u);
        fat_entry(2, end);
    }
    else
    {
        put16(boot + 17, 16u);
        put16(boot + 19, (lh_u16_t)sectors);
        put16(boot + 22, fat_sectors);
    }
    put16(boot + 510, 0xaa55u);
    fat_entry(0, wide ? 0x0ffffff8u : 0xfff8u);
    fat_entry(1, end);
    fat_entry(FIRST_CLUSTER, last_cluster);
    fat_entry(last_cluster, end);
    fat_entry(5, end);
    lh_u8_t *root = media + BASE + fat_offset + 2u * fat_bytes;
    directory_entry(root, "FILE    BIN", 0x20, FIRST_CLUSTER, 700);
    directory_entry(root + 32, "LOCKED  BIN", 0x21, 5, 64);
    directory_entry(root + 64, "EMPTY   BIN", 0x20, 0, 0);
    memset(media + cluster_offset(FIRST_CLUSTER), 0x31, SECTOR);
    memset(media + cluster_offset(last_cluster), 0x72, SECTOR);
    memset(media + cluster_offset(5), 0x83, SECTOR);
}

/**
 * @brief Count and optionally reject complete block writes.
 * @param[in,out] context RAM disk.
 * @param[in] first First block index.
 * @param[in] count Block count.
 * @param[in] data Source bytes.
 * @return Underlying write result or injected failure.
 */
static lh_bool_t
write_blocks(void *context, lh_u64_t first, lh_usize_t count, const lh_u8_t *data)
{
    ++writes;
    return writes != fail_write && original_write(context, first, count, data);
}

/**
 * @brief Count flushes and simulate a failure.
 * @param[in,out] context Live RAM disk.
 * @return true unless a failure is requested.
 */
static lh_bool_t
flush(void *context)
{
    ++flushes;
    return context && !fail_flush;
}

/**
 * @brief Exercise a requested case on one FAT variant.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    writes = flushes = fail_write = 0;
    fail_flush = false;
    const char *suite = lh_test_entry_get_suite(lh_test_get_entry(test));
    wide = !strcmp(suite, "fs.fat32");
    lh_test_require(test, wide || !strcmp(suite, "fs.fat16"));
    cnor_fs_fat_kind_t kind = wide ? CNOR_FS_FAT_KIND_32 : CNOR_FS_FAT_KIND_16;
    lh_u32_t sectors = wide ? WIDE_SECTORS : SMALL_SECTORS;
    lh_usize_t length = (lh_usize_t)sectors * SECTOR;
    lh_usize_t media_size = BASE + length + BASE;
    fixture(sectors);
    memcpy(expected, media, media_size);
    cnor_fs_ramdisk_t disk;
    lh_test_require(test,
                    cnor_fs_ramdisk_init(&disk, media, media_size,
                                         !strcmp(selected, "write_large") ? BASE : SECTOR, true));
    original_write = disk.block.write;
    disk.block.write = write_blocks;
    disk.block.flush = flush;
    cnor_fs_fat_t volume;
    cnor_fs_fat_slot_t slots[3];
    lh_u8_t scratch[BASE], data[40], readback[40];
    memset(data, 0x44, sizeof(data));
    if (!strcmp(selected, "write_policy"))
    {
        disk.block.write = NULL;
        lh_test_require(test, !cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE, length,
                                                      slots, 3, scratch, sizeof(scratch)));
        disk.block.write = write_blocks;
        disk.block.flush = NULL;
        lh_test_require(test, !cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE, length,
                                                      slots, 3, scratch, sizeof(scratch)));
        disk.block.flush = flush;
        lh_test_require(test, !cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE - 1u, length,
                                                      slots, 3, scratch, sizeof(scratch)));
        lh_test_require(test, !cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE, length + 1u,
                                                      slots, 3, scratch, sizeof(scratch)));
        disk.block.geometry.bytes = BASE;
        disk.block.geometry.count = media_size / BASE;
        if (wide)
        {
            put32(media + BASE + 32, sectors - 1u);
        }
        else
        {
            put16(media + BASE + 19, (lh_u16_t)(sectors - 1u));
        }
        lh_test_require(test, !cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE, length,
                                                      slots, 3, scratch, sizeof(scratch)));
        fixture(sectors);
        disk.block.geometry.bytes = SECTOR;
        disk.block.geometry.count = media_size / SECTOR;
        lh_test_require(test, cnor_fs_fat_init(&volume, kind, &disk.block, BASE, length, slots, 3,
                                               scratch, sizeof(scratch)));
        lh_test_require(test, !volume.fs.write);
        lh_u32_t cookie;
        lh_test_require(test, !volume.fs.open(&volume, "file.bin", CNOR_FS_WRITE, &cookie));
        lh_test_require(test, !writes && !flushes && !memcmp(media, expected, media_size));
        return;
    }
    lh_test_require(test, cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE, length, slots, 3,
                                                 scratch, sizeof(scratch)));
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount = {0}, *mounts[1];
    cnor_fs_vfs_file_t file = {0};
    lh_test_require(test, cnor_fs_vfs_init(&vfs, mounts, 1));
    lh_test_require(test, cnor_fs_vfs_mount(&vfs, &mount, "disk", &volume.fs));
    lh_usize_t actual = 99;
    if (!strcmp(selected, "write_bounds"))
    {
        lh_u32_t cookie = 0;
        lh_test_require(test, !volume.fs.open(&volume, "file.bin", (cnor_fs_mode_t)0, &cookie) &&
                                  !cookie);
        lh_test_require(test, !cnor_fs_vfs_open(&vfs, "/disk/locked.bin", CNOR_FS_WRITE, &file));
        lh_test_require(test,
                        !cnor_fs_vfs_open(&vfs, "/disk/locked.bin", CNOR_FS_READ_WRITE, &file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ, &file));
        lh_test_require(test,
                        !volume.fs.write(&volume, file.cookie, 0, data, sizeof(data), &actual));
        lh_test_require(test, cnor_fs_vfs_close(&file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/empty.bin", CNOR_FS_WRITE, &file));
        lh_test_require(test, !cnor_fs_vfs_write(&file, data, 1, &actual));
        lh_test_require(test,
                        volume.fs.write(&volume, file.cookie, 0, NULL, 0, &actual) && !actual);
        lh_test_require(test, cnor_fs_vfs_close(&file));
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_WRITE, &file));
        actual = 99;
        lh_test_require(test, !volume.fs.read(&volume, file.cookie, 0, readback, 1, &actual));
        lh_test_require(test, !volume.fs.write(&volume, 0, 0, data, 1, &actual));
        lh_test_require(test, !volume.fs.write(&volume, file.cookie, UINT64_MAX, data, 1, &actual));
        lh_test_require(test, !volume.fs.write(&volume, file.cookie, 701, NULL, 0, &actual));
        lh_test_require(test, cnor_fs_vfs_seek(&file, 680));
        lh_test_require(test, !cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
        lh_test_require(test, actual == 99);
        lh_u64_t position;
        lh_test_require(test, cnor_fs_vfs_tell(&file, &position) && position == 680);
        lh_test_require(test, !writes && !flushes && !memcmp(media, expected, media_size));
    }
    else
    {
        lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ_WRITE, &file));
        lh_test_require(test, cnor_fs_vfs_seek(&file, 500));
        if (!strcmp(selected, "write_corruption"))
        {
            fat_copy(1, last_cluster, FIRST_CLUSTER);
            memcpy(expected, media, media_size);
            lh_test_require(test, !cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
            lh_test_require(test, actual == 99 && !writes && !flushes);
        }
        else if (!strcmp(selected, "write_write_failure"))
        {
            fail_write = 2;
            lh_test_require(test, !cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
            lh_test_require(test, actual == 99 && writes == 2 && !flushes);
            memcpy(expected + cluster_offset(FIRST_CLUSTER) + 500, data, 12);
            lh_u64_t position;
            lh_test_require(test, cnor_fs_vfs_tell(&file, &position) && position == 500);
        }
        else if (!strcmp(selected, "write_flush_failure"))
        {
            fail_flush = true;
            lh_test_require(test, !cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
            lh_test_require(test, actual == 99 && writes == 2 && flushes == 1);
            memcpy(expected + cluster_offset(FIRST_CLUSTER) + 500, data, 12);
            memcpy(expected + cluster_offset(last_cluster), data + 12, 28);
            lh_u64_t position;
            lh_test_require(test, cnor_fs_vfs_tell(&file, &position) && position == 500);
        }
        else
        {
            lh_test_require(test, !strcmp(selected, "write_fragment") ||
                                      !strcmp(selected, "write_large"));
            lh_test_require(test, cnor_fs_vfs_write(&file, data, sizeof(data), &actual) &&
                                      actual == sizeof(data));
            lh_test_require(test, writes == 2 && flushes == 1);
            memcpy(expected + cluster_offset(FIRST_CLUSTER) + 500, data, 12);
            memcpy(expected + cluster_offset(last_cluster), data + 12, 28);
            lh_test_require(test, cnor_fs_vfs_seek(&file, 699));
            lh_test_require(test, cnor_fs_vfs_write(&file, data, 1, &actual) && actual == 1);
            expected[cluster_offset(last_cluster) + 187] = data[0];
            lh_test_require(test, cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&mount));
            lh_test_require(test, cnor_fs_fat_init(&volume, kind, &disk.block, BASE, length, slots,
                                                   3, scratch, sizeof(scratch)));
            lh_test_require(test, cnor_fs_vfs_mount(&vfs, &mount, "disk", &volume.fs));
            lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ, &file));
            lh_u64_t size;
            lh_test_require(test, cnor_fs_vfs_size(&file, &size) && size == 700);
            lh_test_require(test, cnor_fs_vfs_seek(&file, 500));
            lh_test_require(test, cnor_fs_vfs_read(&file, readback, sizeof(readback), &actual) &&
                                      actual == sizeof(readback) &&
                                      !memcmp(data, readback, sizeof(data)));
            lh_test_require(test, cnor_fs_vfs_seek(&file, 699));
            lh_test_require(test, cnor_fs_vfs_read(&file, readback, sizeof(readback), &actual) &&
                                      actual == 1 && readback[0] == data[0]);
        }
    }
    lh_test_require(test, !memcmp(media, expected, media_size));
    lh_test_require(test, cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&mount));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.fat16", "write_policy", run_case),
    lh_test_entry_initializer("fs.fat16", "write_bounds", run_case),
    lh_test_entry_initializer("fs.fat16", "write_fragment", run_case),
    lh_test_entry_initializer("fs.fat16", "write_large", run_case),
    lh_test_entry_initializer("fs.fat16", "write_corruption", run_case),
    lh_test_entry_initializer("fs.fat16", "write_write_failure", run_case),
    lh_test_entry_initializer("fs.fat16", "write_flush_failure", run_case),
    lh_test_entry_initializer("fs.fat32", "write_policy", run_case),
    lh_test_entry_initializer("fs.fat32", "write_bounds", run_case),
    lh_test_entry_initializer("fs.fat32", "write_fragment", run_case),
    lh_test_entry_initializer("fs.fat32", "write_large", run_case),
    lh_test_entry_initializer("fs.fat32", "write_corruption", run_case),
    lh_test_entry_initializer("fs.fat32", "write_write_failure", run_case),
    lh_test_entry_initializer("fs.fat32", "write_flush_failure", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
