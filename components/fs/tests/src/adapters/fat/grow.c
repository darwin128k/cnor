/**
 * @file
 * @brief Verify every change of files and directories on FAT16 and FAT32 media.
 */
#include "cnor/fs/fat/create.h"
#include "cnor/fs/fat/mkdir.h"
#include "cnor/fs/fat/remove.h"
#include "cnor/fs/fat/rename.h"
#include "cnor/fs/fat/resize.h"
#include "cnor/fs/fat/stamp.h"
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
 * @brief Fixture sector and cluster size.
 */
#ifndef SECTOR
#    define SECTOR 512u
#endif /* SECTOR */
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
 * @brief Initial length of the fixture file, inside its second cluster.
 */
#ifndef LENGTH
#    define LENGTH 700u
#endif /* LENGTH */
/**
 * @brief Records of the fixed FAT16 root and of one cluster.
 */
#ifndef RECORDS
#    define RECORDS 16u
#endif /* RECORDS */
/**
 * @brief Garbage in every free cluster; no program may ever see it.
 */
#ifndef FOREIGN
#    define FOREIGN 0xb7
#endif /* FOREIGN */
/**
 * @brief Contents of the fixture file.
 */
#ifndef CONTENT
#    define CONTENT 0x31
#endif /* CONTENT */

/**
 * @brief Volume variant and layout of the current fixture.
 */
struct layout
{
    /**
     * @brief Whether the volume is FAT32.
     */
    bool wide;
    /**
     * @brief Volume length in sectors.
     */
    lh_u32_t sectors;
    /**
     * @brief Offset of the first table.
     */
    lh_usize_t fat;
    /**
     * @brief Length of one table.
     */
    lh_usize_t fat_bytes;
    /**
     * @brief Offset of the root directory.
     */
    lh_usize_t root;
    /**
     * @brief Offset of cluster two.
     */
    lh_usize_t data;
    /**
     * @brief Number of data clusters.
     */
    lh_u32_t clusters;
};
/**
 * @brief Volume variant and layout of the current fixture.
 */
static struct layout layout;
/**
 * @brief Complete medium.
 */
static lh_u8_t media[WIDE_SECTORS * SECTOR];
/**
 * @brief Copy for comparison.
 */
static lh_u8_t saved[sizeof(media)];
/**
 * @brief Number of attempted write callbacks.
 */
static unsigned writes;
/**
 * @brief First one-based write to fail, zero when inactive.
 */
static unsigned fail_first;
/**
 * @brief Last one-based write to fail.
 */
static unsigned fail_last;
/**
 * @brief Underlying RAM disk writer.
 */
static cnor_fs_block_write_fn_t original_write;
/**
 * @brief RAM disk of the fixture.
 */
static cnor_fs_ramdisk_t disk;
/**
 * @brief Mounted volume.
 */
static cnor_fs_fat_t volume;
/**
 * @brief Open files of the volume.
 */
static cnor_fs_fat_slot_t slots[3];
/**
 * @brief Transfer scratch of the volume.
 */
static lh_u8_t scratch[SECTOR];
/**
 * @brief Namespace of the volume.
 */
static cnor_fs_vfs_t vfs;
/**
 * @brief Mount of the volume.
 */
static cnor_fs_vfs_mount_t mount;
/**
 * @brief Mount table.
 */
static cnor_fs_vfs_mount_t *mounts[1];

/**
 * @brief Encode a test word.
 * @param[out] data Destination.
 * @param[in] value Fixture value.
 */
static void
put16(lh_u8_t *data, lh_u32_t value)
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
    put16(data, value);
    put16(data + 2, value >> 16u);
}

/**
 * @brief Decode a test word.
 * @param[in] data Source.
 * @return Decoded value.
 */
static lh_u32_t
get16(const lh_u8_t *data)
{
    return data[0] | (lh_u32_t)data[1] << 8u;
}

/**
 * @brief Decode a test double word.
 * @param[in] data Source.
 * @return Decoded value.
 */
static lh_u32_t
get32(const lh_u8_t *data)
{
    return get16(data) | get16(data + 2) << 16u;
}

/**
 * @brief Set both copies of one table entry.
 * @param[in] cluster Cluster number.
 * @param[in] value Fixture successor.
 */
static void
fat_put(lh_u32_t cluster, lh_u32_t value)
{
    for (unsigned copy = 0; copy < 2u; ++copy)
    {
        lh_u8_t *table = media + layout.fat + copy * layout.fat_bytes;
        if (layout.wide)
        {
            put32(table + cluster * 4u, value);
        }
        else
        {
            put16(table + cluster * 2u, value);
        }
    }
}

/**
 * @brief Read one table entry.
 * @param[in] cluster Cluster number.
 * @return Defined bits of the first copy.
 */
static lh_u32_t
fat_get(lh_u32_t cluster)
{
    const lh_u8_t *table = media + layout.fat;
    return layout.wide ? get32(table + cluster * 4u) & 0x0fffffffu : get16(table + cluster * 2u);
}

/**
 * @brief Count the free clusters of the medium.
 * @return Number of zero entries.
 */
static lh_u32_t
free_clusters(void)
{
    lh_u32_t count = 0;
    for (lh_u32_t i = 0; i < layout.clusters; ++i)
    {
        count += !fat_get(i + 2u);
    }
    return count;
}

/**
 * @brief Construct a directory record.
 * @param[out] entry Fixture destination.
 * @param[in] name Eleven padded bytes.
 * @param[in] attr File attributes.
 * @param[in] cluster First cluster.
 * @param[in] size File length.
 */
static void
record(lh_u8_t *entry, const char *name, lh_u8_t attr, lh_u32_t cluster, lh_u32_t size)
{
    memcpy(entry, name, 11);
    entry[11] = attr;
    put16(entry + 26, cluster);
    put32(entry + 28, size);
}

/**
 * @brief Build a long name of two records for the following short record.
 * @param[out] entry First of the two records.
 * @param[in] alias Eleven padded bytes of the short name.
 * @param[in] text Long name of 14 to 26 letters.
 */
static void
long_name(lh_u8_t *entry, const char *alias, const char *text)
{
    static const lh_u8_t units[13] = {1, 3, 5, 7, 9, 14, 16, 18, 20, 22, 24, 28, 30};
    lh_usize_t length = strlen(text);
    lh_u8_t sum = 0;
    for (lh_usize_t i = 0; i < 11u; ++i)
    {
        sum = (lh_u8_t)((sum >> 1u | sum << 7u) + (lh_u8_t)alias[i]);
    }
    for (unsigned part = 0; part < 2u; ++part)
    {
        lh_u8_t *lfn = entry + part * 32u;
        memset(lfn, 0xff, 32);
        lfn[0] = part ? 1u : 0x42u;
        lfn[11] = 0x0f;
        lfn[12] = 0;
        lfn[13] = sum;
        put16(lfn + 26, 0);
        for (lh_usize_t i = 0; i < 13u; ++i)
        {
            lh_usize_t at = (part ? 0u : 13u) + i;
            put16(lfn + units[i], at < length ? (lh_u32_t)text[at] : at == length ? 0u : 0xffffu);
        }
    }
}

/**
 * @brief Construct a volume with one file, one directory and garbage everywhere else.
 * @param[in] wide Whether to build FAT32.
 */
static void
fixture(bool wide)
{
    lh_u32_t reserved = wide ? 32u : 1u;
    lh_u32_t fat_sectors = wide ? 520u : 20u;
    lh_u32_t end = wide ? 0xffffffffu : 0xffffu;
    layout.wide = wide;
    layout.sectors = wide ? WIDE_SECTORS : SMALL_SECTORS;
    layout.fat = (lh_usize_t)reserved * SECTOR;
    layout.fat_bytes = (lh_usize_t)fat_sectors * SECTOR;
    layout.root = layout.fat + layout.fat_bytes * 2u;
    layout.data = layout.root + (wide ? 0u : SECTOR);
    layout.clusters = (lh_u32_t)(layout.sectors - layout.data / SECTOR);
    memset(media, 0, layout.data);
    memset(media + layout.data, FOREIGN, (lh_usize_t)layout.clusters * SECTOR);
    put16(media + 11, SECTOR);
    media[13] = 1u;
    put16(media + 14, reserved);
    media[16] = 2u;
    media[21] = 0xf8u;
    put16(media + 510, 0xaa55u);
    if (wide)
    {
        put32(media + 32, layout.sectors);
        put32(media + 36, fat_sectors);
        put32(media + 44, 2u);
        put16(media + 48, 1u);
        put32(media + SECTOR, 0x41615252u);
        put32(media + SECTOR + 484, 0x61417272u);
        memset(media + layout.root, 0, SECTOR);
        fat_put(2, end);
    }
    else
    {
        put16(media + 17, RECORDS);
        put16(media + 19, layout.sectors);
        put16(media + 22, fat_sectors);
    }
    fat_put(0, wide ? 0x0ffffff8u : 0xfff8u);
    fat_put(1, end);
    fat_put(3, 6);
    fat_put(6, end);
    fat_put(4, end);
    /* The reserved upper bits of a free FAT32 entry must survive an allocation. */
    fat_put(7, wide ? 0xa0000000u : 0u);
    record(media + layout.root, "FILE    BIN", 0x20, 3, LENGTH);
    record(media + layout.root + 32, "SUB        ", 0x10, 4, 0);
    memset(media + layout.data + SECTOR, CONTENT, SECTOR);
    memset(media + layout.data + 4u * SECTOR, CONTENT, LENGTH - SECTOR);
    memset(media + layout.data + 2u * SECTOR, 0, SECTOR);
    record(media + layout.data + 2u * SECTOR, ".          ", 0x10, 4, 0);
    record(media + layout.data + 2u * SECTOR + 32, "..         ", 0x10, 0, 0);
    if (wide)
    {
        put32(media + SECTOR + 488, free_clusters());
    }
}

/**
 * @brief Reject the selected range of block writes.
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
    if (fail_first && writes >= fail_first && writes <= fail_last)
    {
        return false;
    }
    return original_write(context, first, count, data);
}

/**
 * @brief Accept a flush of the immediate RAM disk.
 * @param[in,out] context RAM disk.
 * @return true for a live disk.
 */
static lh_bool_t
flush(void *context)
{
    return context != NULL;
}

/**
 * @brief Forget every open file and mount the medium as after a restart.
 * @return true if the volume is mounted with all optional operations.
 */
static bool
remount(void)
{
    lh_usize_t size = (lh_usize_t)layout.sectors * SECTOR;
    fail_first = 0;
    memset(&mount, 0, sizeof(mount));
    if (!cnor_fs_ramdisk_init(&disk, media, size, SECTOR, true))
    {
        return false;
    }
    original_write = disk.block.write;
    disk.block.write = write_blocks;
    disk.block.flush = flush;
    return cnor_fs_fat_write_init(&volume, layout.wide ? CNOR_FS_FAT_KIND_32 : CNOR_FS_FAT_KIND_16,
                                  &disk.block, 0, size, slots, 3, scratch, sizeof(scratch)) &&
           cnor_fs_fat_resize_enable(&volume) && cnor_fs_fat_create_enable(&volume) &&
           cnor_fs_fat_remove_enable(&volume) && cnor_fs_fat_mkdir_enable(&volume) &&
           cnor_fs_fat_rename_enable(&volume) && cnor_fs_vfs_init(&vfs, mounts, 1) &&
           cnor_fs_vfs_mount(&vfs, &mount, "disk", &volume.fs);
}

/**
 * @brief Check that both tables agree and that the stored free count is right.
 * @return true for consistent tables.
 */
static bool
consistent(void)
{
    return !memcmp(media + layout.fat, media + layout.fat + layout.fat_bytes, layout.fat_bytes) &&
           (!layout.wide || get32(media + SECTOR + 488) == free_clusters());
}

/**
 * @brief Compare a whole file with its content followed by zeros.
 * @param[in] path Absolute path.
 * @param[in] size Expected length.
 * @param[in] filled Number of leading content bytes.
 * @return true if every byte matches.
 */
static bool
matches(const char *path, lh_u32_t size, lh_u32_t filled)
{
    cnor_fs_vfs_file_t file = {0};
    lh_u64_t length;
    lh_usize_t actual;
    lh_u8_t byte;
    bool ok = cnor_fs_vfs_open(&vfs, path, CNOR_FS_READ, &file) &&
              cnor_fs_vfs_size(&file, &length) && length == size;
    for (lh_u32_t i = 0; ok && i < size; ++i)
    {
        ok = cnor_fs_vfs_read(&file, &byte, 1, &actual) && actual == 1 &&
             byte == (i < filled ? CONTENT : 0);
    }
    return cnor_fs_vfs_close(&file) && ok;
}

/**
 * @brief Set the length of the fixture file.
 * @param[in] size New length.
 * @return Result of the operation.
 */
static bool
resize(lh_u32_t size)
{
    cnor_fs_vfs_file_t file = {0};
    bool ok = cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_WRITE, &file) &&
              cnor_fs_vfs_resize(&file, size);
    return cnor_fs_vfs_close(&file) && ok;
}

/**
 * @brief Make and mount the empty volume of the FAT variant that the suite of a test names.
 * @param[in] test Running test.
 * @return true if the volume is mounted.
 */
static lh_bool_t
prepare(const lh_test_t *test)
{
    writes = fail_first = fail_last = 0;
    fixture(!strcmp(lh_test_entry_get_suite(lh_test_get_entry(test)), "fs.fat32"));
    return remount();
}

/**
 * @brief Create files and see them under the given names after a restart.
 * @param[in,out] test Running test.
 */
static void
test_create(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    cnor_fs_entry_t entry;
    cnor_fs_metadata_t metadata;
    lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/notes.txt"));
    lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/UPPER"));
    lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/Sub/half.BIN"));
    memcpy(saved, media, sizeof(media));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk/notes.txt"));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk/NOTES.TXT"));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk/file.bin"));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk/sub"));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk/what?.txt"));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk/final dot."));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk/missing/file"));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk/file.bin/file"));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk"));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/other/file"));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, NULL));
    lh_test_require(test, !memcmp(saved, media, sizeof(media)));
    lh_test_require(test, remount());
    lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/disk", 2, &entry) &&
                              !strcmp(entry.name, "notes.txt"));
    lh_test_require(test, entry.metadata.kind == CNOR_FS_KIND_FILE && !entry.metadata.size);
    lh_test_require(test,
                    cnor_fs_vfs_readdir(&vfs, "/disk", 3, &entry) && !strcmp(entry.name, "UPPER"));
    lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/disk", 4, &entry));
    lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/disk/sub", 0, &entry) &&
                              !strcmp(entry.name, "half.BIN"));
    lh_test_require(test,
                    cnor_fs_vfs_stat(&vfs, "/disk/SUB/HALF.bin", &metadata) && !metadata.size);
    lh_test_require(test, consistent() && matches("/disk/file.bin", LENGTH, LENGTH));
}

/**
 * @brief Extend a file within its cluster and beyond, and fill a new one.
 * @param[in,out] test Running test.
 */
static void
test_grow(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    cnor_fs_vfs_file_t file = {0};
    lh_u8_t data[64];
    lh_usize_t actual;
    lh_u32_t available = free_clusters();
    lh_test_require(test,
                    resize(LENGTH + 100u) && matches("/disk/file.bin", LENGTH + 100u, LENGTH));
    lh_test_require(test, free_clusters() == available);
    lh_test_require(test, resize(SECTOR * 5u + 1u) &&
                              matches("/disk/file.bin", SECTOR * 5u + 1u, LENGTH));
    lh_test_require(test, free_clusters() == available - 4u && consistent());
    lh_test_require(test, !layout.wide || get32(media + layout.fat + 7u * 4u) >> 28u == 0xau);
    lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/new"));
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/new", CNOR_FS_READ_WRITE, &file));
    memset(data, CONTENT, sizeof(data));
    lh_test_require(test, !cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
    lh_test_require(test, cnor_fs_vfs_resize(&file, SECTOR + sizeof(data)));
    lh_test_require(test, cnor_fs_vfs_write(&file, data, sizeof(data), &actual) &&
                              actual == sizeof(data));
    lh_test_require(test, cnor_fs_vfs_close(&file) && consistent());
    lh_test_require(test, remount());
    lh_test_require(test, matches("/disk/new", SECTOR + sizeof(data), sizeof(data)));
    lh_test_require(test, matches("/disk/file.bin", SECTOR * 5u + 1u, LENGTH));
}

/**
 * @brief Shorten a file, empty it and prove that its old bytes do not return.
 * @param[in,out] test Running test.
 */
static void
test_shrink(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    lh_u32_t available = free_clusters();
    lh_test_require(test, resize(600u) && matches("/disk/file.bin", 600u, 600u));
    lh_test_require(test, free_clusters() == available);
    lh_test_require(test, resize(SECTOR) && matches("/disk/file.bin", SECTOR, SECTOR));
    lh_test_require(test, free_clusters() == available + 1u && consistent());
    lh_test_require(test, resize(10u) && resize(LENGTH) && matches("/disk/file.bin", LENGTH, 10u));
    lh_test_require(test, resize(0u) && matches("/disk/file.bin", 0u, 0u));
    lh_test_require(test, free_clusters() == available + 2u && consistent());
    lh_test_require(test, !get16(media + layout.root + 26) && !get16(media + layout.root + 20));
    lh_test_require(test, remount() && resize(LENGTH) && matches("/disk/file.bin", LENGTH, 0u));
    lh_test_require(test, free_clusters() == available && consistent());
}

/**
 * @brief Refuse lengths without a permitted, exclusive and valid file.
 * @param[in,out] test Running test.
 */
static void
test_refuse(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    cnor_fs_vfs_file_t file = {0}, other = {0};
    cnor_fs_fat_t plain = volume;
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ_WRITE, &file));
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ, &other));
    memcpy(saved, media, sizeof(media));
    lh_test_require(test, !cnor_fs_vfs_resize(&file, 1u) && !cnor_fs_vfs_resize(&other, 1u));
    lh_test_require(test, !volume.fs.resize(&volume, other.cookie, 1u) &&
                              !volume.fs.resize(&volume, 0u, 1u));
    lh_test_require(test, cnor_fs_vfs_close(&other) && !cnor_fs_vfs_resize(&other, 1u));
    lh_test_require(test, !cnor_fs_vfs_resize(&file, (lh_u64_t)UINT32_MAX + 1u));
    lh_test_require(test, !cnor_fs_vfs_resize(&file, UINT32_MAX));
    lh_test_require(test, cnor_fs_vfs_resize(&file, LENGTH));
    lh_test_require(test, !memcmp(saved, media, sizeof(media)));
    fat_put(6, 7);
    memcpy(saved, media, sizeof(media));
    lh_test_require(test,
                    !cnor_fs_vfs_resize(&file, 1u) && !cnor_fs_vfs_resize(&file, SECTOR * 3u));
    lh_test_require(test, !memcmp(saved, media, sizeof(media)));
    lh_test_require(test, cnor_fs_vfs_close(&file));
    plain.fs.write = NULL;
    lh_test_require(test, !cnor_fs_fat_resize_enable(&plain) && !cnor_fs_fat_create_enable(&plain));
    lh_test_require(test, !cnor_fs_fat_remove_enable(&plain) && !cnor_fs_fat_mkdir_enable(&plain));
    lh_test_require(test, !cnor_fs_fat_remove_enable(NULL) && !cnor_fs_fat_mkdir_enable(NULL));
    lh_test_require(test, !cnor_fs_fat_resize_enable(NULL) && !cnor_fs_fat_create_enable(NULL));
    volume.fs.create = NULL;
    volume.fs.resize = NULL;
    volume.fs.remove = NULL;
    volume.fs.mkdir = NULL;
    volume.fs.rename = NULL;
    lh_test_require(test, !cnor_fs_vfs_remove(&vfs, "/disk/file.bin") &&
                              !cnor_fs_vfs_mkdir(&vfs, "/disk/new"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk/new"));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk/new"));
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ, &file) == false);
}

/**
 * @brief Fill a directory, reuse a deleted record and meet garbage behind the end.
 * @param[in,out] test Running test.
 */
static void
test_directory(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    char path[] = "/disk/f0";
    cnor_fs_entry_t entry;
    lh_u8_t *root = media + layout.root;
    /* Another system may leave old records behind the end mark. */
    record(root + 3u * 32u, "OLD        ", 0x20, 0, 0);
    root[4u * 32u] = 0xe5;
    lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/first"));
    lh_test_require(test, !root[3u * 32u] && !cnor_fs_vfs_readdir(&vfs, "/disk", 3, &entry));
    for (unsigned i = 3; i < RECORDS; ++i)
    {
        path[7] = (char)('a' + i);
        lh_test_require(test, cnor_fs_vfs_create(&vfs, path));
    }
    root[5u * 32u] = 0xe5;
    lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/again") &&
                              !memcmp(root + 5u * 32u, "AGAIN", 5));
    lh_u32_t available = free_clusters();
    if (!layout.wide)
    {
        memcpy(saved, media, sizeof(media));
        lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk/more"));
        lh_test_require(test, !memcmp(saved, media, sizeof(media)));
        for (unsigned i = 0; i < RECORDS - 2u; ++i)
        {
            char below[] = "/disk/sub/f0";
            below[11] = (char)('a' + i);
            lh_test_require(test, cnor_fs_vfs_create(&vfs, below));
        }
        lh_test_require(test, free_clusters() == available);
        lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/sub/more"));
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/disk/sub", RECORDS - 2u, &entry));
    }
    else
    {
        lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/more"));
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/disk", RECORDS, &entry));
    }
    lh_test_require(test, !strcmp(entry.name, "more"));
    lh_test_require(test, free_clusters() == available - 1u && consistent());
    lh_test_require(test, remount() && matches("/disk/file.bin", LENGTH, LENGTH));
}

/**
 * @brief Remove files, long names and directories, and keep what must stay.
 * @param[in,out] test Running test.
 */
static void
test_remove(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    cnor_fs_vfs_file_t file = {0};
    cnor_fs_entry_t entry;
    cnor_fs_metadata_t metadata;
    lh_u8_t *root = media + layout.root;
    lh_u8_t *below = media + layout.data + 2u * SECTOR;
    lh_u32_t available = free_clusters();
    /* A long name of two records in front of a read-only file and behind an orphan. */
    record(root + 2u * 32u, "LOCKED  BIN", 0x21, 0, 0);
    record(below + 2u * 32u, "KEEP       ", 0x20, 0, 0);
    long_name(below + 3u * 32u, "LONGNA~1TXT", "long name of it.t");
    record(below + 5u * 32u, "LONGNA~1TXT", 0x20, 0, 0);
    record(below + 6u * 32u, "AFTER      ", 0x20, 0, 0);
    lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/disk/sub/long name of it.t", &metadata));
    memcpy(saved, media, sizeof(media));
    lh_test_require(test, !cnor_fs_vfs_remove(&vfs, "/disk/locked.bin"));
    lh_test_require(test, !cnor_fs_vfs_remove(&vfs, "/disk/sub"));
    lh_test_require(test, !cnor_fs_vfs_remove(&vfs, "/disk/missing") &&
                              !cnor_fs_vfs_remove(&vfs, "/disk"));
    lh_test_require(test, !cnor_fs_vfs_remove(&vfs, "/disk/file.bin/x") &&
                              !cnor_fs_vfs_remove(&vfs, NULL));
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ, &file));
    lh_test_require(test, !cnor_fs_vfs_remove(&vfs, "/disk/file.bin") && cnor_fs_vfs_close(&file));
    lh_test_require(test, !memcmp(saved, media, sizeof(media)));
    lh_test_require(test, cnor_fs_vfs_remove(&vfs, "/disk/sub/long name of it.t"));
    lh_test_require(test,
                    below[3u * 32u] == 0xe5 && below[4u * 32u] == 0xe5 && below[5u * 32u] == 0xe5);
    lh_test_require(test, below[2u * 32u] == 'K' && below[6u * 32u] == 'A');
    lh_test_require(test, !cnor_fs_vfs_remove(&vfs, "/disk/sub"));
    lh_test_require(test, cnor_fs_vfs_remove(&vfs, "/disk/sub/keep") &&
                              cnor_fs_vfs_remove(&vfs, "/disk/sub/after"));
    lh_test_require(test,
                    cnor_fs_vfs_remove(&vfs, "/disk/sub") && free_clusters() == available + 1u);
    lh_test_require(test, cnor_fs_vfs_remove(&vfs, "/disk/file.bin") &&
                              free_clusters() == available + 3u);
    lh_test_require(test, remount() && consistent());
    lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/disk", 0, &entry) &&
                              !strcmp(entry.name, "LOCKED.BIN"));
    lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/disk", 1, &entry));
}

/**
 * @brief Create nested directories, use them and remove them again.
 * @param[in,out] test Running test.
 */
static void
test_mkdir(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    cnor_fs_entry_t entry;
    cnor_fs_metadata_t metadata;
    lh_u32_t available = free_clusters();
    lh_test_require(test, cnor_fs_vfs_mkdir(&vfs, "/disk/box") &&
                              cnor_fs_vfs_mkdir(&vfs, "/disk/box/inner"));
    lh_test_require(test, !cnor_fs_vfs_mkdir(&vfs, "/disk/box") &&
                              !cnor_fs_vfs_mkdir(&vfs, "/disk/file.bin"));
    lh_test_require(test, !cnor_fs_vfs_mkdir(&vfs, "/disk/none/x") &&
                              !cnor_fs_vfs_mkdir(&vfs, "/disk/a:b"));
    lh_test_require(test, !cnor_fs_vfs_mkdir(&vfs, "/disk") && !cnor_fs_vfs_mkdir(&vfs, NULL));
    lh_test_require(test, free_clusters() == available - 2u && consistent());
    lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/box/inner/file"));
    lh_test_require(test, remount());
    lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/disk/box/inner", &metadata) &&
                              metadata.kind == CNOR_FS_KIND_DIRECTORY);
    lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/disk/box", 0, &entry) &&
                              !strcmp(entry.name, "inner"));
    lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/disk/box", 1, &entry));
    lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/disk/box/inner", 0, &entry) &&
                              !strcmp(entry.name, "file"));
    /* Follow the links: a record of the root names box, box names itself, the root and inner. */
    const lh_u8_t *box = media + layout.root + 2u * 32u;
    lh_u32_t outer = get16(box + 26);
    const lh_u8_t *links = media + layout.data + (outer - 2u) * SECTOR;
    lh_test_require(test, links[0] == '.' && links[1] == ' ' && links[11] == 0x10 &&
                              get16(links + 26) == outer);
    lh_test_require(test, links[32] == '.' && links[33] == '.' && !get16(links + 32 + 26));
    links = media + layout.data + (get16(links + 64 + 26) - 2u) * SECTOR;
    lh_test_require(test, links[33] == '.' && get16(links + 32 + 26) == outer);
    lh_test_require(test, !cnor_fs_vfs_remove(&vfs, "/disk/box") &&
                              !cnor_fs_vfs_remove(&vfs, "/disk/box/inner"));
    lh_test_require(test, cnor_fs_vfs_remove(&vfs, "/disk/box/inner/file"));
    lh_test_require(test, cnor_fs_vfs_remove(&vfs, "/disk/box/inner") &&
                              cnor_fs_vfs_remove(&vfs, "/disk/box"));
    lh_test_require(test, free_clusters() == available && consistent());
}

/**
 * @brief Look for an entry.
 * @param[in] path Absolute path.
 * @return true if the name exists.
 */
static bool
exists(const char *path)
{
    cnor_fs_metadata_t metadata;
    return cnor_fs_vfs_stat(&vfs, path, &metadata);
}

/**
 * @brief Rename and move files and directories, and refuse what would damage the tree.
 * @param[in,out] test Running test.
 */
static void
test_rename(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    cnor_fs_vfs_file_t file = {0};
    cnor_fs_entry_t entry;
    lh_u8_t *root = media + layout.root;
    lh_u8_t *below = media + layout.data + 2u * SECTOR;
    lh_u32_t available = free_clusters();
    record(root + 2u * 32u, "LOCKED  BIN", 0x21, 0, 0);
    long_name(below + 2u * 32u, "LONGNA~1TXT", "long name of it.t");
    record(below + 4u * 32u, "LONGNA~1TXT", 0x20, 0, 0);
    put16(root + 22, 0x1234u);
    lh_test_require(test, cnor_fs_vfs_mkdir(&vfs, "/disk/box") &&
                              cnor_fs_vfs_mkdir(&vfs, "/disk/sub/in"));
    memcpy(saved, media, sizeof(media));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/missing", "/disk/new"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/locked.bin", "/disk/new"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk/sub"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk/FILE.BIN"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk/a|b"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk/none/new"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/other/new"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk", "/disk/new"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, NULL, "/disk/new"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/file.bin", NULL));
    /* A directory must not disappear into itself, whatever the case of its name. */
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/sub", "/disk/sub/new"));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/sub", "/disk/SUB/in/new"));
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ, &file));
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk/new") &&
                              cnor_fs_vfs_close(&file));
    lh_test_require(test, !memcmp(saved, media, sizeof(media)));
    /* In place: the record keeps its position, its time and its clusters. */
    lh_test_require(test, cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk/new.txt"));
    lh_test_require(test, !memcmp(root, "NEW     TXT", 11) && root[12] == 0x18 &&
                              get16(root + 22) == 0x1234u);
    lh_test_require(test, !exists("/disk/file.bin") && matches("/disk/new.txt", LENGTH, LENGTH));
    /* A move, also of an open tree and of a file with a long name. */
    lh_test_require(test, cnor_fs_vfs_rename(&vfs, "/disk/new.txt", "/disk/sub/in/deep"));
    lh_test_require(test, root[0] == 0xe5 && !exists("/disk/new.txt"));
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/sub/in/deep", CNOR_FS_READ, &file));
    lh_test_require(test, cnor_fs_vfs_rename(&vfs, "/disk/sub", "/disk/box/sub") &&
                              cnor_fs_vfs_close(&file));
    lh_test_require(test, matches("/disk/box/sub/in/deep", LENGTH, LENGTH) && !exists("/disk/sub"));
    const lh_u8_t *box = root + 3u * 32u;
    lh_test_require(test, !memcmp(box, "BOX", 3) && below[32] == '.' &&
                              get16(below + 32 + 26) == get16(box + 26));
    lh_test_require(
        test, cnor_fs_vfs_rename(&vfs, "/disk/box/sub/long name of it.t", "/disk/box/sub/short"));
    lh_test_require(test,
                    below[2u * 32u] == 0xe5 && below[3u * 32u] == 0xe5 && below[4u * 32u] == 'S');
    lh_test_require(test, cnor_fs_vfs_rename(&vfs, "/disk/box/sub", "/disk/top"));
    lh_test_require(test, !get16(below + 32 + 26) && matches("/disk/top/in/deep", LENGTH, LENGTH));
    lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/disk/box", 0, &entry));
    lh_test_require(test, remount() && matches("/disk/top/in/deep", LENGTH, LENGTH) &&
                              exists("/disk/top/short"));
    lh_test_require(test, free_clusters() == available - 2u && consistent());
    /* A parent link that is none must not be overwritten. */
    below[33] = 'x';
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/top", "/disk/box/top"));
    lh_test_require(test, exists("/disk/top") && !exists("/disk/box/top"));
}

/**
 * @brief Fail single writes and stop all writes at every point of a rename.
 * @param[in,out] test Running test.
 */
static void
test_rename_failure(lh_test_t *test)
{
    lh_test_require(test, prepare(test));

    /**
     * @brief Old and new name, and where the contents of the fixture file are then.
     */
    static const struct
    {
        /**
         * @brief Old and new name.
         */
        const char *from, *to;
        /**
         * @brief Path of the file under the old and the new name.
         */
        const char *before, *after;
    } moves[] = {{"/disk/file.bin", "/disk/new.bin", "/disk/file.bin", "/disk/new.bin"},
                 {"/disk/file.bin", "/disk/box/new", "/disk/file.bin", "/disk/box/new"},
                 {"/disk/sub", "/disk/box/sub", "/disk/sub/long name of it.t",
                  "/disk/box/sub/long name of it.t"},
                 {"/disk/sub/long name of it.t", "/disk/box/it", "/disk/sub/long name of it.t",
                  "/disk/box/it"}};

    lh_u8_t *below = media + layout.data + 2u * SECTOR;
    for (unsigned i = 0; i < sizeof(moves) / sizeof(moves[0]) * 2u; ++i)
    {
        unsigned kind = i / 2u;
        bool stop = i % 2u;
        for (unsigned at = 1;; ++at)
        {
            fixture(layout.wide);
            long_name(below + 2u * 32u, "LONGNA~1TXT", "long name of it.t");
            record(below + 4u * 32u, "LONGNA~1TXT", 0x20, kind < 2u ? 0u : 3u,
                   kind < 2u ? 0u : LENGTH);
            if (kind >= 2u)
            {
                media[layout.root] = 0xe5;
            }
            lh_test_require(test, remount() && cnor_fs_vfs_mkdir(&vfs, "/disk/box"));
            lh_u32_t available = free_clusters();
            writes = 0;
            fail_first = at;
            fail_last = stop ? UINT32_MAX : at;
            bool ok = cnor_fs_vfs_rename(&vfs, moves[kind].from, moves[kind].to);
            unsigned reached = writes;
            lh_test_require(test, remount());
            bool before = exists(moves[kind].before);
            bool after = exists(moves[kind].after);
            /* Never without a name, and with two of them only if nothing could be undone. */
            lh_test_require(test, before || after);
            lh_test_require(test, stop || before != after);
            lh_test_require(test, !ok || (after && !before));
            lh_test_require(test, !before || matches(moves[kind].before, LENGTH, LENGTH));
            lh_test_require(test, !after || matches(moves[kind].after, LENGTH, LENGTH));
            lh_test_require(test, free_clusters() == available && consistent());
            /* The directory box has taken the free first record of the root. */
            if (kind == 2u && before != after)
            {
                lh_u32_t parent = get16(below + 32 + 26);
                lh_test_require(test, after ? parent == get16(media + layout.root + 26)
                                            : !parent || stop);
            }
            if (reached < at)
            {
                lh_test_require(test, ok);
                break;
            }
            lh_test_require(test, !ok);
        }
    }
}

/**
 * @brief Create, list, number and remove long names of every kind.
 * @param[in,out] test Running test.
 */
static void
test_long(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    static const char *const names[] = {"Mixed.txt", "My long notes.txt", "my LONG list.txt",
                                        "\xd0\x9f\xd0\xbb\xd0\xb0\xd0\xbd \xe2\x82\xac.txt"};
    char path[300] = "/disk/sub/";
    cnor_fs_entry_t entry;
    lh_u8_t *below = media + layout.data + 2u * SECTOR;
    /* Another system may leave records behind the end mark, and holes that are too short. */
    for (unsigned i = 3; i < RECORDS; ++i)
    {
        record(below + i * 32u, "OLD        ", 0x20, 0, 0);
    }
    for (unsigned i = 0; i < 4u; ++i)
    {
        strcpy(path + 10, names[i]);
        lh_test_require(test, cnor_fs_vfs_create(&vfs, path) && !cnor_fs_vfs_create(&vfs, path));
        lh_test_require(test, !cnor_fs_vfs_mkdir(&vfs, path));
    }
    lh_test_require(test, remount());
    for (unsigned i = 0; i < 4u; ++i)
    {
        lh_test_require(test, cnor_fs_vfs_readdir(&vfs, "/disk/sub", i, &entry) &&
                                  !strcmp(entry.name, names[i]));
    }
    lh_test_require(test, !cnor_fs_vfs_readdir(&vfs, "/disk/sub", 4, &entry));
    lh_test_require(test, !memcmp(below + 3u * 32u, "MIXED   TXT", 11) && !below[3u * 32u + 12]);
    lh_test_require(test, !memcmp(below + 6u * 32u, "MYLONG~1TXT", 11));
    lh_test_require(test, !memcmp(below + 9u * 32u, "MYLONG~2TXT", 11));
    lh_test_require(test, !memcmp(below + 11u * 32u, "_____~1 TXT", 11) && !below[12u * 32u]);
    lh_test_require(test,
                    exists("/disk/sub/MY LONG NOTES.TXT") && exists("/disk/sub/mylong~1.txt"));
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, "/disk/sub/mylong~1.txt"));
    lh_test_require(test, cnor_fs_vfs_remove(&vfs, "/disk/sub/Mixed.txt"));
    lh_test_require(test, below[2u * 32u] == 0xe5 && below[3u * 32u] == 0xe5);
    lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/sub/needs more than two.txt"));
    lh_test_require(test, below[2u * 32u] == 0xe5 && !memcmp(below + 14u * 32u, "NEEDSM~1TXT", 11));
    /* One record is left in the cluster, so this name continues in the next one. */
    lh_u32_t available = free_clusters();
    lh_test_require(test, cnor_fs_vfs_mkdir(&vfs, "/disk/sub/Across two clusters") && consistent());
    lh_test_require(test, free_clusters() == available - 2u && below[15u * 32u] == 0x42u);
    lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/sub/Across two clusters/file"));
    /* More equal beginnings than one pass over the directory can number. */
    for (unsigned i = 3; i <= 40u; ++i)
    {
        strcpy(path, "/disk/sub/My long file number ");
        char *end = path + strlen(path);
        if (i >= 10u)
        {
            *end++ = (char)('0' + i / 10u);
        }
        *end++ = (char)('0' + i % 10u);
        strcpy(end, ".txt");
        lh_test_require(test, cnor_fs_vfs_create(&vfs, path));
    }
    lh_test_require(test, exists("/disk/sub/mylong~9.txt") && exists("/disk/sub/mylon~40.txt"));
    lh_test_require(test, !exists("/disk/sub/mylon~41.txt"));
    lh_test_require(test, cnor_fs_vfs_remove(&vfs, "/disk/sub/My long file number 20.txt"));
    lh_test_require(test, !exists("/disk/sub/mylon~20.txt"));
    lh_test_require(test, cnor_fs_vfs_create(&vfs, "/disk/sub/My long gap.txt") &&
                              exists("/disk/sub/mylon~20.txt"));
    memset(path + 10, 'n', 256);
    path[10 + 256] = 0;
    lh_test_require(test, !cnor_fs_vfs_create(&vfs, path));
    path[10 + 255] = 0;
    lh_test_require(test, cnor_fs_vfs_create(&vfs, path) && exists(path));
    /* Renaming only the case is refused; everything else works in both directions. */
    lh_test_require(test, !cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk/File.bin"));
    lh_test_require(test, cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk/The same file.bin"));
    lh_test_require(test, matches("/disk/the same file.bin", LENGTH, LENGTH) &&
                              !exists("/disk/file.bin"));
    lh_test_require(test,
                    cnor_fs_vfs_rename(&vfs, "/disk/The same file.bin", "/disk/Another file.bin"));
    lh_test_require(test, cnor_fs_vfs_rename(&vfs, "/disk/Another file.bin", "/disk/file.bin"));
    lh_test_require(test, cnor_fs_vfs_rename(&vfs, "/disk/sub", "/disk/Long directory name"));
    lh_test_require(test, remount() && matches("/disk/file.bin", LENGTH, LENGTH) && consistent());
    lh_test_require(test, exists("/disk/long directory name/across two clusters/file"));
    if (!layout.wide)
    {
        /* The fixed root has sixteen records, and a long name must not take a part of it. */
        for (unsigned i = 0; cnor_fs_vfs_readdir(&vfs, "/disk", i, &entry); ++i)
        {
            lh_test_require(test, i < RECORDS);
        }
        memcpy(saved, media, sizeof(media));
        memset(path, 'r', sizeof(path));
        memcpy(path, "/disk/", 6);
        path[6 + 15u * 13u] = 0;
        lh_test_require(test, !cnor_fs_vfs_create(&vfs, path) && !cnor_fs_vfs_mkdir(&vfs, path));
        lh_test_require(test, consistent() && !memcmp(saved, media, layout.data));
    }
}

/**
 * @brief Prove that a directory lists nothing but expected names.
 * @param[in] path Directory.
 * @param[in] allowed Names, each between two bars.
 * @return true if no other name appears.
 */
static bool
lists_only(const char *path, const char *allowed)
{
    cnor_fs_entry_t entry;
    char quoted[sizeof(entry.name) + 2u];
    for (unsigned i = 0; cnor_fs_vfs_readdir(&vfs, path, i, &entry); ++i)
    {
        lh_usize_t length = strlen(entry.name);
        quoted[0] = '|';
        memcpy(quoted + 1, entry.name, length);
        strcpy(quoted + 1 + length, "|");
        if (!strstr(allowed, quoted))
        {
            return false;
        }
    }
    return true;
}

/**
 * @brief Change something with a long name in the full directory of the fixture.
 * @param[in] kind Zero to create a file, one to create a directory, two to rename a
 * file in its directory, three to move it.
 * @return Result of the operation.
 */
static bool
change_long(unsigned kind)
{
    return kind == 0   ? cnor_fs_vfs_create(&vfs, "/disk/sub/A new long name")
           : kind == 1 ? cnor_fs_vfs_mkdir(&vfs, "/disk/sub/A new long name")
           : kind == 2 ? cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk/A new long name")
                       : cnor_fs_vfs_rename(&vfs, "/disk/file.bin", "/disk/sub/A new long name");
}

/**
 * @brief Fail single writes and stop all writes while a long name is stored.
 * @param[in,out] test Running test.
 */
static void
test_long_failure(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    /* The last one leaves the end mark in the middle, the others need a new cluster. */
    static const unsigned used[] = {16u, 15u, 14u, 3u};
    lh_u8_t *below = media + layout.data + 2u * SECTOR;
    for (unsigned i = 0; i < 4u * 4u * 2u; ++i)
    {
        unsigned kind = i % 4u;
        unsigned count = used[i / 4u % 4u];
        bool stop = i >= 16u;
        for (unsigned at = 1;; ++at)
        {
            fixture(layout.wide);
            for (unsigned j = 2; j < RECORDS; ++j)
            {
                record(below + j * 32u, j < count ? "KEEP0      " : "OLD        ", 0x20, 0, 0);
                below[j * 32u + 4u] = (lh_u8_t)('A' + j);
            }
            if (count < RECORDS)
            {
                below[count * 32u] = 0;
            }
            lh_test_require(test, remount());
            writes = 0;
            fail_first = at;
            fail_last = stop ? UINT32_MAX : at;
            bool ok = change_long(kind);
            unsigned reached = writes;
            lh_test_require(test, remount());
            const char *path = kind == 2u ? "/disk/A new long name" : "/disk/sub/A new long name";
            bool after = exists(path);
            lh_test_require(test, lists_only("/disk", "|FILE.BIN|SUB|A new long name|"));
            lh_test_require(test, lists_only("/disk/sub",
                                             "|A new long name|KEEPC|KEEPD|KEEPE|KEEPF|KEEPG|KEEPH|"
                                             "KEEPI|KEEPJ|KEEPK|KEEPL|KEEPM|KEEPN|KEEPO|KEEPP|"));
            /* A stop between both tables makes the directory unreadable until it is repaired. */
            bool torn = memcmp(media + layout.fat, media + layout.fat + layout.fat_bytes,
                               layout.fat_bytes) != 0;
            lh_test_require(test, exists("/disk/sub/keepc") || (stop && torn));
            lh_test_require(test, !ok || after);
            lh_test_require(test, stop || ok == after || kind >= 2u);
            if (kind >= 2u)
            {
                bool before = exists("/disk/file.bin");
                lh_test_require(test, (before || after) && (stop || before != after));
                lh_test_require(test, !before || matches("/disk/file.bin", LENGTH, LENGTH));
                lh_test_require(test, !after || matches(path, LENGTH, LENGTH));
            }
            if (reached < at)
            {
                lh_test_require(test, ok && consistent());
                break;
            }
            lh_test_require(test, !ok || layout.wide);
        }
    }
}

/**
 * @brief Use the very last cluster and give everything back when one is missing.
 * @param[in,out] test Running test.
 */
static void
test_space(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    /* Leave exactly three free clusters: one before the file and two at the end. */
    for (lh_u32_t i = 0; i < layout.clusters - 2u; ++i)
    {
        if (!fat_get(i + 2u) && i != 3u)
        {
            fat_put(i + 2u, layout.wide ? 0x0ffffff7u : 0xfff7u);
        }
    }
    if (layout.wide)
    {
        put32(media + SECTOR + 488, free_clusters());
    }
    lh_test_require(test, free_clusters() == 3u);
    memcpy(saved, media, layout.data);
    lh_test_require(test, !resize(SECTOR * 5u + 1u));
    lh_test_require(test, !memcmp(saved, media, layout.data));
    lh_test_require(test, matches("/disk/file.bin", LENGTH, LENGTH));
    lh_test_require(test, resize(SECTOR * 5u) && !free_clusters() && consistent());
    lh_test_require(test, matches("/disk/file.bin", SECTOR * 5u, LENGTH));
    lh_test_require(test,
                    !resize(SECTOR * 5u + 1u) && matches("/disk/file.bin", SECTOR * 5u, LENGTH));
    lh_test_require(test,
                    !cnor_fs_vfs_mkdir(&vfs, "/disk/box") && !free_clusters() && consistent());
    lh_test_require(test, resize(LENGTH) && !memcmp(saved, media, layout.data));
    /* Fourteen files fill the directory; one more name there would need a second cluster. */
    char path[] = "/disk/sub/a";
    for (unsigned i = 0; i < 14u; ++i)
    {
        path[sizeof(path) - 2u] = (char)('a' + i);
        lh_test_require(test, cnor_fs_vfs_create(&vfs, path));
    }
    lh_test_require(test, free_clusters() == 3u && resize(SECTOR * 4u) && free_clusters() == 1u);
    memcpy(saved, media, layout.data);
    lh_test_require(test, !cnor_fs_vfs_mkdir(&vfs, "/disk/sub/box"));
    lh_test_require(test, !memcmp(saved, media, layout.data) && consistent());
    lh_test_require(test, cnor_fs_vfs_mkdir(&vfs, "/disk/box") && !free_clusters() && consistent());
    lh_test_require(test, cnor_fs_vfs_remove(&vfs, "/disk/box") && resize(LENGTH) &&
                              free_clusters() == 3u);
    lh_test_require(test, cnor_fs_vfs_mkdir(&vfs, "/disk/sub/box") && free_clusters() == 1u &&
                              consistent());
}

/**
 * @brief Change the fixture in one way.
 * @param[in] kind Zero to extend, one to shorten, two to create a file, three to
 * create a directory, four to remove the file.
 * @return Result of the operation.
 */
static bool
change(unsigned kind)
{
    return kind == 0   ? resize(SECTOR * 4u)
           : kind == 1 ? resize(100u)
           : kind == 2 ? cnor_fs_vfs_create(&vfs, "/disk/new")
           : kind == 3 ? cnor_fs_vfs_mkdir(&vfs, "/disk/new")
                       : cnor_fs_vfs_remove(&vfs, "/disk/file.bin");
}

/**
 * @brief Fail every single write once and require a complete rollback or completion.
 * @param[in,out] test Running test.
 */
static void
test_failure(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    for (unsigned kind = 0; kind < 5u; ++kind)
    {
        fixture(layout.wide);
        lh_test_require(test, remount());
        writes = 0;
        lh_test_require(test, change(kind));
        unsigned total = writes;
        lh_test_require(test, total);
        for (unsigned i = 1; i <= total; ++i)
        {
            fixture(layout.wide);
            lh_u32_t available = free_clusters();
            lh_test_require(test, remount());
            writes = 0;
            fail_first = fail_last = i;
            bool ok = change(kind);
            /* Only the free-cluster count is advice and may fail silently. */
            lh_test_require(test, !ok || layout.wide);
            lh_test_require(test, remount());
            if (kind == 4u)
            {
                lh_test_require(test, ok || matches("/disk/file.bin", LENGTH, LENGTH) ||
                                          !exists("/disk/file.bin"));
                continue;
            }
            if (kind == 1u && !ok)
            {
                /* A shortened file can be left with a surplus cluster or as before. */
                cnor_fs_vfs_file_t file = {0};
                if (cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ, &file))
                {
                    lh_test_require(test, cnor_fs_vfs_close(&file));
                    lh_test_require(test, matches("/disk/file.bin", LENGTH, LENGTH) ||
                                              matches("/disk/file.bin", 100u, 100u));
                }
                continue;
            }
            if (kind != 1u)
            {
                lh_test_require(
                    test, matches("/disk/file.bin", ok && !kind ? SECTOR * 4u : LENGTH, LENGTH));
            }
            lh_test_require(test, ok || free_clusters() == available);
        }
    }
}

/**
 * @brief Stop writing at every point, as after a power failure, and look for foreign data.
 * @param[in,out] test Running test.
 */
static void
test_interruption(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    for (unsigned kind = 0; kind < 5u; ++kind)
    {
        for (unsigned i = 1;; ++i)
        {
            fixture(layout.wide);
            lh_test_require(test, remount());
            writes = 0;
            fail_first = i;
            fail_last = UINT32_MAX;
            bool ok = change(kind);
            unsigned reached = writes;
            lh_test_require(test, remount());
            cnor_fs_vfs_file_t file = {0};
            if (cnor_fs_vfs_open(&vfs, "/disk/file.bin", CNOR_FS_READ, &file))
            {
                lh_test_require(test, cnor_fs_vfs_close(&file));
                lh_test_require(test, matches("/disk/file.bin", LENGTH, LENGTH) ||
                                          matches("/disk/file.bin", SECTOR * 4u, LENGTH) ||
                                          matches("/disk/file.bin", 100u, 100u));
            }
            else
            {
                lh_test_require(test, kind == 4u ? !exists("/disk/file.bin")
                                                 : !ok && kind != 2u && kind != 3u);
            }
            if (reached < i)
            {
                lh_test_require(test, ok);
                break;
            }
        }
    }
}

/**
 * @brief Time of the simulated clock.
 */
static lh_datetime_t wall;

/**
 * @brief Answer with the simulated time.
 * @param[in] context Pointer to a flag, false for a stopped clock.
 * @param[out] now Simulated time.
 * @return Value of the flag.
 */
static lh_bool_t
read_wall(void *context, lh_datetime_t *now)
{
    const bool *running = context;
    if (!*running)
    {
        return false;
    }
    *now = wall;
    return true;
}

/**
 * @brief Compare all dates of one record.
 * @param[in] entry Directory record.
 * @param[in] created Packed creation date and time.
 * @param[in] fraction Hundredths of the creation time.
 * @param[in] written Packed date and time of the last write.
 * @return true if the last access agrees with the last write as well.
 */
static bool
dated(const lh_u8_t *entry, lh_u32_t created, lh_u8_t fraction, lh_u32_t written)
{
    return entry[13] == fraction && get32(entry + 14) == created && get32(entry + 22) == written &&
           get16(entry + 18) == written >> 16u;
}

/**
 * @brief Date creation, writing and length changes, and keep dates otherwise.
 * @param[in,out] test Running test.
 */
static void
test_stamp(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    /* Written by hand: 4 March 2026 05:06:08 and 31 December 2107 23:59:58. */
    const lh_u32_t first = 0x5c6428c4u, last = 0xff9fbf7du;
    bool running = true;
    cnor_fs_clock_t clock = {read_wall, &running};
    cnor_fs_clock_t empty = {NULL, NULL};
    cnor_fs_fat_t plain = volume;
    cnor_fs_vfs_file_t file = {0}, other = {0};
    const lh_u8_t *root = media + layout.root;
    const lh_u8_t *created = root + 2u * 32u;
    lh_u8_t byte = 1;
    lh_usize_t actual;
    unsigned before;
    cnor_fs_metadata_t metadata;
    cnor_fs_entry_t entry;
    wall = (lh_datetime_t){{2026, 3, 4}, {5, 6, 9}};
    plain.fs.write = NULL;
    lh_test_require(test, !cnor_fs_fat_stamp_enable(NULL, &clock) &&
                              !cnor_fs_fat_stamp_enable(&plain, &clock));
    lh_test_require(test, !cnor_fs_fat_stamp_enable(&volume, NULL) &&
                              !cnor_fs_fat_stamp_enable(&volume, &empty));
    lh_test_require(test, cnor_fs_fat_stamp_enable(&volume, &clock));

    lh_test_require(test,
                    cnor_fs_vfs_create(&vfs, "/disk/new") && dated(created, first, 100u, first));
    lh_test_require(test, cnor_fs_vfs_mkdir(&vfs, "/disk/dir") &&
                              dated(created + 32, first, 100u, first));
    const lh_u8_t *links = media + layout.data + (get16(created + 32 + 26) - 2u) * SECTOR;
    lh_test_require(test, links[0] == '.' && dated(links, first, 100u, first));
    lh_test_require(test, links[33] == '.' && dated(links + 32, first, 100u, first));

    /* A new length dates the file at once and a write when the file is closed. */
    wall = (lh_datetime_t){{2107, 12, 31}, {23, 59, 59}};
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/new", CNOR_FS_READ_WRITE, &file));
    lh_test_require(test, cnor_fs_vfs_resize(&file, 10u) && dated(created, first, 100u, last));
    wall = (lh_datetime_t){{2026, 3, 4}, {5, 6, 8}};
    lh_test_require(test, cnor_fs_vfs_write(&file, &byte, 1, &actual) &&
                              dated(created, first, 100u, last));
    lh_test_require(test, cnor_fs_vfs_close(&file) && dated(created, first, 100u, first));
    lh_test_require(test, get32(created + 28) == 10u && consistent());

    /* The stored time comes back, in units of two seconds. */
    wall.time.second = 8u;
    lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/disk/new", &metadata) && metadata.size == 10u);
    lh_test_require(test, lh_datetime_equals(&metadata.written, &wall));
    lh_test_require(test,
                    cnor_fs_vfs_readdir(&vfs, "/disk", 3, &entry) && !strcmp(entry.name, "dir"));
    lh_test_require(test, lh_datetime_equals(&entry.metadata.written, &wall));
    lh_test_require(test,
                    cnor_fs_vfs_stat(&vfs, "/disk", &metadata) && !metadata.written.date.month);

    /* Reading and renaming date nothing. */
    wall = (lh_datetime_t){{2107, 12, 31}, {23, 59, 59}};
    before = writes;
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/new", CNOR_FS_READ_WRITE, &file));
    lh_test_require(test, cnor_fs_vfs_read(&file, &byte, 1, &actual) && cnor_fs_vfs_close(&file));
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/new", CNOR_FS_READ, &other) &&
                              cnor_fs_vfs_close(&other));
    lh_test_require(test, writes == before);
    lh_test_require(test, cnor_fs_vfs_rename(&vfs, "/disk/new", "/disk/named") &&
                              dated(created, first, 100u, first));

    /* A time that cannot be stored does not keep a file open. */
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/named", CNOR_FS_WRITE, &file));
    lh_test_require(test, cnor_fs_vfs_write(&file, &byte, 1, &actual));
    fail_first = writes + 1u;
    fail_last = UINT32_MAX;
    lh_test_require(test, cnor_fs_vfs_close(&file) && dated(created, first, 100u, first));
    fail_first = 0;
    lh_test_require(test, !volume.fs.close(&volume, 1u));

    /* A clock without a usable answer leaves old dates and gives new files the first one. */
    for (unsigned i = 0; i < 6u; ++i)
    {
        static const lh_datetime_t wrong[] = {
            {{1979, 12, 31}, {0, 0, 0}}, {{2108, 1, 1}, {0, 0, 0}},  {{2026, 2, 29}, {0, 0, 0}},
            {{2026, 2, 1}, {24, 0, 0}},  {{2026, 2, 1}, {0, 60, 0}}, {{2026, 2, 1}, {0, 0, 60}}};
        char path[] = "/disk/w0";
        wall = wrong[i];
        path[7] = (char)('0' + i);
        lh_test_require(test, cnor_fs_vfs_create(&vfs, path) &&
                                  dated(created + (2u + i) * 32u, 0x210000u, 0, 0x210000u));
    }
    running = false;
    before = writes;
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/named", CNOR_FS_WRITE, &file));
    lh_test_require(test, cnor_fs_vfs_write(&file, &byte, 1, &actual) && writes == before + 1u);
    lh_test_require(test, cnor_fs_vfs_close(&file) && writes == before + 1u);
    lh_test_require(test, dated(created, first, 100u, first));

    /* Another system may have stored anything; only complete times are reported. */
    static const lh_u32_t broken[] = {0u,          0x5c040000u, 0x5da40000u, 0x5c600000u,
                                      0x5c64c000u, 0x5c640780u, 0x5c64001eu};
    for (lh_usize_t i = 0; i < sizeof(broken) / sizeof(broken[0]); ++i)
    {
        put32(media + layout.root + 2u * 32u + 22, broken[i]);
        lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/disk/named", &metadata));
        lh_test_require(test, !metadata.written.date.year && !metadata.written.date.month);
    }
    put32(media + layout.root + 2u * 32u + 22, last);
    lh_test_require(test, cnor_fs_vfs_stat(&vfs, "/disk/named", &metadata));
    wall = (lh_datetime_t){{2107, 12, 31}, {23, 59, 58}};
    lh_test_require(test, lh_datetime_equals(&metadata.written, &wall));
}

/**
 * @brief Number of blocks read.
 */
static unsigned reads;
/**
 * @brief Underlying RAM disk reader.
 */
static cnor_fs_block_read_fn_t original_read;

/**
 * @brief Count the blocks that are read.
 * @param[in,out] context RAM disk.
 * @param[in] first First block index.
 * @param[in] count Block count.
 * @param[out] data Destination bytes.
 * @return Underlying read result.
 */
static lh_bool_t
read_blocks(void *context, lh_u64_t first, lh_usize_t count, lh_u8_t *data)
{
    reads += (unsigned)count;
    return original_read(context, first, count, data);
}

/**
 * @brief Write and read a long file in small pieces without repeated walks along its chain.
 * @param[in,out] test Running test.
 */
static void
test_sequential(lh_test_t *test)
{
    lh_test_require(test, prepare(test));
    cnor_fs_vfs_file_t file = {0}, other = {0};
    lh_u8_t data[128], seen[128];
    lh_usize_t actual;
    const unsigned pieces = 400u;
    original_read = disk.block.read;
    disk.block.read = read_blocks;
    /* The new clusters interleave with a second file, so the chain is not in order. */
    lh_test_require(test,
                    cnor_fs_vfs_create(&vfs, "/disk/a") && cnor_fs_vfs_create(&vfs, "/disk/b"));
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/a", CNOR_FS_READ_WRITE, &file));
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/b", CNOR_FS_WRITE, &other));
    for (lh_u32_t i = 1u; i <= 100u; ++i)
    {
        lh_test_require(test, cnor_fs_vfs_resize(&file, i * SECTOR) &&
                                  cnor_fs_vfs_resize(&other, i * SECTOR));
    }
    lh_test_require(test, cnor_fs_vfs_close(&other));
    reads = 0;
    for (unsigned i = 0; i < pieces; ++i)
    {
        memset(data, (int)(i % 251u), sizeof(data));
        lh_test_require(test, cnor_fs_vfs_write(&file, data, sizeof(data), &actual) &&
                                  actual == sizeof(data));
    }
    /* One walk of 100 clusters in two tables, one step per cluster, one block per piece. */
    lh_test_require(test, reads <= 200u + 200u + pieces);
    lh_test_require(test, cnor_fs_vfs_seek(&file, 0));
    reads = 0;
    for (unsigned i = 0; i < pieces; ++i)
    {
        memset(data, (int)(i % 251u), sizeof(data));
        lh_test_require(test, cnor_fs_vfs_read(&file, seen, sizeof(seen), &actual) &&
                                  actual == sizeof(seen));
        lh_test_require(test, !memcmp(seen, data, sizeof(data)));
    }
    lh_test_require(test, reads <= 200u + pieces);
    /* Jumps in both directions. */
    for (unsigned i = 0; i < pieces; ++i)
    {
        unsigned piece = i * 149u % pieces;
        lh_test_require(test, cnor_fs_vfs_seek(&file, piece * sizeof(seen)));
        lh_test_require(test, cnor_fs_vfs_read(&file, seen, sizeof(seen), &actual) &&
                                  seen[0] == piece % 251u);
    }
    /* The remembered cluster now belongs to another file. */
    lh_test_require(test, cnor_fs_vfs_seek(&file, 99u * SECTOR));
    lh_test_require(test,
                    cnor_fs_vfs_read(&file, seen, sizeof(seen), &actual) && actual == sizeof(seen));
    lh_test_require(test, cnor_fs_vfs_resize(&file, 10u * SECTOR));
    lh_test_require(test, cnor_fs_vfs_open(&vfs, "/disk/b", CNOR_FS_WRITE, &other));
    lh_test_require(test, cnor_fs_vfs_resize(&other, 200u * SECTOR) && cnor_fs_vfs_close(&other));
    lh_test_require(test, cnor_fs_vfs_resize(&file, 100u * SECTOR) &&
                              cnor_fs_vfs_seek(&file, 99u * SECTOR));
    memset(data, 0xee, sizeof(data));
    lh_test_require(test, cnor_fs_vfs_write(&file, data, sizeof(data), &actual));
    lh_test_require(test, cnor_fs_vfs_close(&file) && matches("/disk/b", 200u * SECTOR, 0) &&
                              consistent());
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.fat16", "grow_create", test_create),
    lh_test_entry_initializer("fs.fat16", "grow_grow", test_grow),
    lh_test_entry_initializer("fs.fat16", "grow_shrink", test_shrink),
    lh_test_entry_initializer("fs.fat16", "grow_refuse", test_refuse),
    lh_test_entry_initializer("fs.fat16", "grow_directory", test_directory),
    lh_test_entry_initializer("fs.fat16", "grow_remove", test_remove),
    lh_test_entry_initializer("fs.fat16", "grow_mkdir", test_mkdir),
    lh_test_entry_initializer("fs.fat16", "grow_rename", test_rename),
    lh_test_entry_initializer("fs.fat16", "grow_rename_failure", test_rename_failure),
    lh_test_entry_initializer("fs.fat16", "grow_long", test_long),
    lh_test_entry_initializer("fs.fat16", "grow_long_failure", test_long_failure),
    lh_test_entry_initializer("fs.fat16", "grow_stamp", test_stamp),
    lh_test_entry_initializer("fs.fat16", "grow_sequential", test_sequential),
    lh_test_entry_initializer("fs.fat16", "grow_space", test_space),
    lh_test_entry_initializer("fs.fat16", "grow_failure", test_failure),
    lh_test_entry_initializer("fs.fat16", "grow_interruption", test_interruption),
    lh_test_entry_initializer("fs.fat32", "grow_create", test_create),
    lh_test_entry_initializer("fs.fat32", "grow_grow", test_grow),
    lh_test_entry_initializer("fs.fat32", "grow_shrink", test_shrink),
    lh_test_entry_initializer("fs.fat32", "grow_refuse", test_refuse),
    lh_test_entry_initializer("fs.fat32", "grow_directory", test_directory),
    lh_test_entry_initializer("fs.fat32", "grow_remove", test_remove),
    lh_test_entry_initializer("fs.fat32", "grow_mkdir", test_mkdir),
    lh_test_entry_initializer("fs.fat32", "grow_rename", test_rename),
    lh_test_entry_initializer("fs.fat32", "grow_rename_failure", test_rename_failure),
    lh_test_entry_initializer("fs.fat32", "grow_long", test_long),
    lh_test_entry_initializer("fs.fat32", "grow_long_failure", test_long_failure),
    lh_test_entry_initializer("fs.fat32", "grow_stamp", test_stamp),
    lh_test_entry_initializer("fs.fat32", "grow_sequential", test_sequential),
    lh_test_entry_initializer("fs.fat32", "grow_space", test_space),
    lh_test_entry_initializer("fs.fat32", "grow_failure", test_failure),
    lh_test_entry_initializer("fs.fat32", "grow_interruption", test_interruption),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
