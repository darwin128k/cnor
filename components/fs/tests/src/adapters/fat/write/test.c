/**
 * @file
 * @brief Verify bounded FAT overwrites on fragmented FAT16 and FAT32 media.
 */
#include "cnor/fs/fat/write.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/vfs.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Report a failed assertion.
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
static uint8_t media[BASE + WIDE_SECTORS * SECTOR + BASE];
/**
 * @brief Independent expected medium for whole-image comparison.
 */
static uint8_t expected[sizeof(media)];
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
static size_t fat_offset;
/**
 * @brief Each FAT table length.
 */
static size_t fat_bytes;
/**
 * @brief First data region offset.
 */
static size_t data_offset;
/**
 * @brief First cluster of the writable fragmented file.
 */
#ifndef FIRST_CLUSTER
#    define FIRST_CLUSTER 3u
#endif /* FIRST_CLUSTER */
/**
 * @brief Last cluster of the writable fragmented file.
 */
static uint32_t last_cluster;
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
put16(uint8_t *data, uint16_t value)
{
    data[0] = (uint8_t)value;
    data[1] = (uint8_t)(value >> 8u);
}

/**
 * @brief Encode a test double word.
 * @param[out] data Destination.
 * @param[in] value Fixture value.
 */
static void
put32(uint8_t *data, uint32_t value)
{
    put16(data, (uint16_t)value);
    put16(data + 2, (uint16_t)(value >> 16u));
}

/**
 * @brief Set a single allocation table entry.
 * @param[in] copy Index of the table.
 * @param[in] cluster Cluster number.
 * @param[in] value Fixture successor.
 */
static void
fat_copy(unsigned copy, uint32_t cluster, uint32_t value)
{
    uint8_t *entry = media + BASE + fat_offset + copy * fat_bytes + cluster * (wide ? 4u : 2u);
    if (wide)
    {
        put32(entry, value);
    }
    else
    {
        put16(entry, (uint16_t)value);
    }
}

/**
 * @brief Set both mirrored allocation entries.
 * @param[in] cluster Cluster number.
 * @param[in] value Fixture successor.
 */
static void
fat_entry(uint32_t cluster, uint32_t value)
{
    fat_copy(0, cluster, value);
    fat_copy(1, cluster, value);
}

/**
 * @brief Locate data cluster bytes.
 * @param[in] cluster Cluster number.
 * @return Byte offset in complete medium.
 */
static size_t
cluster_offset(uint32_t cluster)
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
directory_entry(uint8_t *entry, const char *name, uint8_t attr, uint32_t cluster, uint32_t size)
{
    memcpy(entry, name, 11);
    entry[11] = attr;
    put16(entry + 20, (uint16_t)(cluster >> 16u));
    put16(entry + 26, (uint16_t)cluster);
    put32(entry + 28, size);
}

/**
 * @brief Construct a fragmented regular file, a read-only file and an empty file.
 * @param[in] sectors Volume extent in sectors.
 */
static void
fixture(uint32_t sectors)
{
    memset(media, 0x9b, sizeof(media));
    uint8_t *boot = media + BASE;
    memset(boot, 0, (size_t)sectors * SECTOR);
    uint16_t reserved = wide ? 32u : 1u;
    uint16_t fat_sectors = wide ? 520u : 20u;
    uint32_t end = wide ? 0x0fffffffu : 0xffffu;
    fat_offset = (size_t)reserved * SECTOR;
    fat_bytes = (size_t)fat_sectors * SECTOR;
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
        put16(boot + 19, (uint16_t)sectors);
        put16(boot + 22, fat_sectors);
    }
    put16(boot + 510, 0xaa55u);
    fat_entry(0, wide ? 0x0ffffff8u : 0xfff8u);
    fat_entry(1, end);
    fat_entry(FIRST_CLUSTER, last_cluster);
    fat_entry(last_cluster, end);
    fat_entry(5, end);
    uint8_t *root = media + BASE + fat_offset + 2u * fat_bytes;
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
write_blocks(void *context, lh_u64_t first, size_t count, const uint8_t *data)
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
 * @param[in] argc Argument count.
 * @param[in] argv Variant and case.
 * @return Zero for success.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 3);
    wide = !strcmp(argv[1], "32");
    CHECK(wide || !strcmp(argv[1], "16"));
    const char *test = argv[2];
    cnor_fs_fat_kind_t kind = wide ? CNOR_FS_FAT_KIND_32 : CNOR_FS_FAT_KIND_16;
    uint32_t sectors = wide ? WIDE_SECTORS : SMALL_SECTORS;
    size_t length = (size_t)sectors * SECTOR;
    size_t media_size = BASE + length + BASE;
    fixture(sectors);
    memcpy(expected, media, media_size);
    cnor_fs_ramdisk_t disk;
    CHECK(cnor_fs_ramdisk_init(&disk, media, media_size, !strcmp(test, "large") ? BASE : SECTOR,
                               true));
    original_write = disk.block.write;
    disk.block.write = write_blocks;
    disk.block.flush = flush;
    cnor_fs_fat_t volume;
    cnor_fs_fat_slot_t slots[3];
    uint8_t scratch[BASE], data[40], readback[40];
    memset(data, 0x44, sizeof(data));
    if (!strcmp(test, "policy"))
    {
        disk.block.write = NULL;
        CHECK(!cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE, length, slots, 3, scratch,
                                      sizeof(scratch)));
        disk.block.write = write_blocks;
        disk.block.flush = NULL;
        CHECK(!cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE, length, slots, 3, scratch,
                                      sizeof(scratch)));
        disk.block.flush = flush;
        CHECK(!cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE - 1u, length, slots, 3,
                                      scratch, sizeof(scratch)));
        CHECK(!cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE, length + 1u, slots, 3,
                                      scratch, sizeof(scratch)));
        disk.block.geometry.bytes = BASE;
        disk.block.geometry.count = media_size / BASE;
        if (wide)
        {
            put32(media + BASE + 32, sectors - 1u);
        }
        else
        {
            put16(media + BASE + 19, (uint16_t)(sectors - 1u));
        }
        CHECK(!cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE, length, slots, 3, scratch,
                                      sizeof(scratch)));
        fixture(sectors);
        disk.block.geometry.bytes = SECTOR;
        disk.block.geometry.count = media_size / SECTOR;
        CHECK(cnor_fs_fat_init(&volume, kind, &disk.block, BASE, length, slots, 3, scratch,
                               sizeof(scratch)));
        CHECK(!volume.fs.write);
        uint32_t cookie;
        CHECK(!volume.fs.open(&volume, "file.bin", CNOR_FS_WRITE, &cookie));
        CHECK(!writes && !flushes && !memcmp(media, expected, media_size));
        return 0;
    }
    CHECK(cnor_fs_fat_write_init(&volume, kind, &disk.block, BASE, length, slots, 3, scratch,
                                 sizeof(scratch)));
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount = {0}, *mounts[1];
    cnor_fs_vfs_file_t file = {0};
    CHECK(cnor_fs_vfs_init(&vfs, mounts, 1));
    CHECK(cnor_fs_vfs_mount(&vfs, &mount, "disk", &volume.fs));
    size_t actual = 99;
    if (!strcmp(test, "bounds"))
    {
        uint32_t cookie = 0;
        CHECK(!volume.fs.open(&volume, "file.bin", (cnor_fs_mode_t)0, &cookie) && !cookie);
        CHECK(!cnor_fs_vfs_open(&vfs, "/disk/locked.bin", CNOR_FS_WRITE, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/disk/locked.bin", CNOR_FS_READ_WRITE, &file));
        CHECK(cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ, &file));
        CHECK(!volume.fs.write(&volume, file.cookie, 0, data, sizeof(data), &actual));
        CHECK(cnor_fs_vfs_close(&file));
        CHECK(cnor_fs_vfs_open(&vfs, "/disk/empty.bin", CNOR_FS_WRITE, &file));
        CHECK(!cnor_fs_vfs_write(&file, data, 1, &actual));
        CHECK(volume.fs.write(&volume, file.cookie, 0, NULL, 0, &actual) && !actual);
        CHECK(cnor_fs_vfs_close(&file));
        CHECK(cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_WRITE, &file));
        actual = 99;
        CHECK(!volume.fs.read(&volume, file.cookie, 0, readback, 1, &actual));
        CHECK(!volume.fs.write(&volume, 0, 0, data, 1, &actual));
        CHECK(!volume.fs.write(&volume, file.cookie, UINT64_MAX, data, 1, &actual));
        CHECK(!volume.fs.write(&volume, file.cookie, 701, NULL, 0, &actual));
        CHECK(cnor_fs_vfs_seek(&file, 680));
        CHECK(!cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
        CHECK(actual == 99);
        lh_u64_t position;
        CHECK(cnor_fs_vfs_tell(&file, &position) && position == 680);
        CHECK(!writes && !flushes && !memcmp(media, expected, media_size));
    }
    else
    {
        CHECK(cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ_WRITE, &file));
        CHECK(cnor_fs_vfs_seek(&file, 500));
        if (!strcmp(test, "corruption"))
        {
            fat_copy(1, last_cluster, FIRST_CLUSTER);
            memcpy(expected, media, media_size);
            CHECK(!cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
            CHECK(actual == 99 && !writes && !flushes);
        }
        else if (!strcmp(test, "write_failure"))
        {
            fail_write = 2;
            CHECK(!cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
            CHECK(actual == 99 && writes == 2 && !flushes);
            memcpy(expected + cluster_offset(FIRST_CLUSTER) + 500, data, 12);
            lh_u64_t position;
            CHECK(cnor_fs_vfs_tell(&file, &position) && position == 500);
        }
        else if (!strcmp(test, "flush_failure"))
        {
            fail_flush = true;
            CHECK(!cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
            CHECK(actual == 99 && writes == 2 && flushes == 1);
            memcpy(expected + cluster_offset(FIRST_CLUSTER) + 500, data, 12);
            memcpy(expected + cluster_offset(last_cluster), data + 12, 28);
            lh_u64_t position;
            CHECK(cnor_fs_vfs_tell(&file, &position) && position == 500);
        }
        else
        {
            CHECK(!strcmp(test, "fragment") || !strcmp(test, "large"));
            CHECK(cnor_fs_vfs_write(&file, data, sizeof(data), &actual) && actual == sizeof(data));
            CHECK(writes == 2 && flushes == 1);
            memcpy(expected + cluster_offset(FIRST_CLUSTER) + 500, data, 12);
            memcpy(expected + cluster_offset(last_cluster), data + 12, 28);
            CHECK(cnor_fs_vfs_seek(&file, 699));
            CHECK(cnor_fs_vfs_write(&file, data, 1, &actual) && actual == 1);
            expected[cluster_offset(last_cluster) + 187] = data[0];
            CHECK(cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&mount));
            CHECK(cnor_fs_fat_init(&volume, kind, &disk.block, BASE, length, slots, 3, scratch,
                                   sizeof(scratch)));
            CHECK(cnor_fs_vfs_mount(&vfs, &mount, "disk", &volume.fs));
            CHECK(cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ, &file));
            lh_u64_t size;
            CHECK(cnor_fs_vfs_size(&file, &size) && size == 700);
            CHECK(cnor_fs_vfs_seek(&file, 500));
            CHECK(cnor_fs_vfs_read(&file, readback, sizeof(readback), &actual) &&
                  actual == sizeof(readback) && !memcmp(data, readback, sizeof(data)));
            CHECK(cnor_fs_vfs_seek(&file, 699));
            CHECK(cnor_fs_vfs_read(&file, readback, sizeof(readback), &actual) && actual == 1 &&
                  readback[0] == data[0]);
        }
    }
    CHECK(!memcmp(media, expected, media_size));
    CHECK(cnor_fs_vfs_close(&file) && cnor_fs_vfs_unmount(&mount));
    return 0;
}
