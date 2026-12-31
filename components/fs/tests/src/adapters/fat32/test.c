/**
 * @file
 * @brief FAT32 high-cluster, VFAT name and malformed disk regressions.
 */
#include "cnor/fs/fat32.h"
#include "cnor/fs/fat16.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/fat/name.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/fs/vfs.h"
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
 * @brief Test sector and cluster size.
 */
#ifndef TEST_SECTOR
#    define TEST_SECTOR 512u
#endif /* TEST_SECTOR */
/**
 * @brief FAT size in sectors, sufficient for 70000 clusters.
 */
#ifndef TEST_FAT_SECTORS
#    define TEST_FAT_SECTORS 550u
#endif /* TEST_FAT_SECTORS */
/**
 * @brief Number of reserved sectors.
 */
#ifndef TEST_RESERVED
#    define TEST_RESERVED 32u
#endif /* TEST_RESERVED */
/**
 * @brief Test data clusters, spanning the 16-bit boundary.
 */
#ifndef TEST_CLUSTERS
#    define TEST_CLUSTERS 70000u
#endif /* TEST_CLUSTERS */
/**
 * @brief First data sector after two allocation tables.
 */
#ifndef TEST_DATA_SECTOR
#    define TEST_DATA_SECTOR (TEST_RESERVED + 2u * TEST_FAT_SECTORS)
#endif /* TEST_DATA_SECTOR */
/**
 * @brief Entire test disk in sectors.
 */
#ifndef TEST_SECTORS
#    define TEST_SECTORS (TEST_DATA_SECTOR + TEST_CLUSTERS)
#endif /* TEST_SECTORS */
/**
 * @brief Second root directory cluster exercises the high word.
 */
#ifndef TEST_HIGH_ROOT
#    define TEST_HIGH_ROOT 65538u
#endif /* TEST_HIGH_ROOT */
/**
 * @brief Second fragmented file cluster exercises the high word.
 */
#ifndef TEST_HIGH_FILE
#    define TEST_HIGH_FILE 65539u
#endif /* TEST_HIGH_FILE */
/**
 * @brief Backing media, held outside the test stack.
 */
static uint8_t media[TEST_SECTORS * TEST_SECTOR];

/**
 * @brief Write a fixture little-endian word.
 * @param[out] data Destination bytes.
 * @param[in] value Fixture value.
 */
static void
put16(uint8_t *data, uint16_t value)
{
    data[0] = (uint8_t)value;
    data[1] = (uint8_t)(value >> 8u);
}

/**
 * @brief Write a fixture little-endian double word.
 * @param[out] data Destination bytes.
 * @param[in] value Fixture value.
 */
static void
put32(uint8_t *data, uint32_t value)
{
    put16(data, (uint16_t)value);
    put16(data + 2, (uint16_t)(value >> 16u));
}

/**
 * @brief Set one FAT32 allocation table entry.
 * @param[in] copy Allocation table index.
 * @param[in] cluster Cluster number.
 * @param[in] value Raw fixture value.
 */
static void
fat_copy(unsigned copy, uint32_t cluster, uint32_t value)
{
    put32(media + (TEST_RESERVED + copy * TEST_FAT_SECTORS) * TEST_SECTOR + cluster * 4u, value);
}

/**
 * @brief Set both allocation table copies.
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
 * @brief Locate a fixture data cluster.
 * @param[in] cluster Cluster number.
 * @return Pointer to the test cluster.
 */
static uint8_t *
cluster_data(uint32_t cluster)
{
    return media + (TEST_DATA_SECTOR + cluster - 2u) * TEST_SECTOR;
}

/**
 * @brief Locate a record in the two-cluster fixture root.
 * @param[in] index Directory entry index.
 * @return Pointer to the complete record.
 */
static uint8_t *
root_entry(unsigned index)
{
    return cluster_data(index < 16u ? 2u : TEST_HIGH_ROOT) + (index % 16u) * 32u;
}

/**
 * @brief Write a short directory record with a 32-bit cluster identifier.
 * @param[out] entry Zeroed fixture directory storage.
 * @param[in] name Eleven padded bytes.
 * @param[in] attr Directory attributes.
 * @param[in] first Starting cluster.
 * @param[in] size File length.
 */
static void
short_entry(uint8_t *entry, const char *name, uint8_t attr, uint32_t first, uint32_t size)
{
    memset(entry, 0, 32);
    memcpy(entry, name, 11);
    entry[11] = attr;
    put16(entry + 20, (uint16_t)(first >> 16u));
    put16(entry + 26, (uint16_t)first);
    put32(entry + 28, size);
}

/**
 * @brief Calculate a fixture alias checksum.
 * @param[in] alias Eleven padded alias bytes.
 * @return Eight-bit checksum.
 */
static uint8_t
alias_sum(const char *alias)
{
    uint8_t sum = 0;
    for (unsigned i = 0; i < 11; ++i)
    {
        sum = (uint8_t)((sum >> 1) + ((sum & 1u) << 7) + (uint8_t)alias[i]);
    }
    return sum;
}

/**
 * @brief Construct a single long-name record using independently specified positions.
 * @param[out] entry Writable record.
 * @param[in] name Terminated UTF-16 fixture.
 * @param[in] length Number of meaningful units.
 * @param[in] ordinal One-based ordinal.
 * @param[in] total Number of records.
 * @param[in] alias Associated short name.
 */
static void
long_entry(uint8_t *entry, const uint16_t *name, size_t length, unsigned ordinal, unsigned total,
           const char *alias)
{
    static const unsigned offsets[] = {1, 3, 5, 7, 9, 14, 16, 18, 20, 22, 24, 28, 30};
    memset(entry, 0, 32);
    entry[0] = (uint8_t)(ordinal | (ordinal == total ? 0x40u : 0));
    entry[11] = 0x0f;
    entry[13] = alias_sum(alias);
    for (unsigned i = 0; i < 13; ++i)
    {
        size_t position = (ordinal - 1u) * 13u + i;
        uint16_t value = position < length ? name[position] : position == length ? 0 : 0xffffu;
        put16(entry + offsets[i], value);
    }
}

/**
 * @brief Populate a valid FAT32 fixture with a long root name crossing clusters.
 */
static void
fixture(void)
{
    memset(media, 0, sizeof(media));
    put16(media + 11, TEST_SECTOR);
    media[13] = 1;
    put16(media + 14, TEST_RESERVED);
    media[16] = 2;
    media[21] = 0xf8;
    put32(media + 32, TEST_SECTORS);
    put32(media + 36, TEST_FAT_SECTORS);
    put32(media + 44, 2);
    put16(media + 510, 0xaa55);
    fat_entry(0, 0x0ffffff8u);
    fat_entry(1, 0x0fffffffu);
    fat_entry(2, TEST_HIGH_ROOT);
    fat_entry(TEST_HIGH_ROOT, 0x0fffffffu);
    fat_entry(7, TEST_HIGH_FILE);
    fat_entry(TEST_HIGH_FILE, 0x0fffffffu);
    fat_entry(8, 0x0fffffffu);
    fat_entry(9, 0x0fffffffu);
    fat_entry(TEST_HIGH_FILE + 1u, 0x0fffffffu);
    for (unsigned i = 0; i < 15; ++i)
    {
        root_entry(i)[0] = 0xe5;
    }
    const char *alias = "LONGNA~1TXT";
    const uint16_t name[] = {'L', 'o', 'n', 'g', ' ', 'n', 'a', 'm', 'e', ' ', 'a', 'c', 'r', 'o',
                             's', 's', ' ', 'c', 'l', 'u', 's', 't', 'e', 'r', '.', 't', 'x', 't'};
    long_entry(root_entry(15), name, sizeof(name) / sizeof(*name), 3, 3, alias);
    long_entry(root_entry(16), name, sizeof(name) / sizeof(*name), 2, 3, alias);
    long_entry(root_entry(17), name, sizeof(name) / sizeof(*name), 1, 3, alias);
    short_entry(root_entry(18), alias, 0x20, 7, 700);
    const uint16_t folder[] = {'L', 'o', 'n', 'g', ' ', 'F', 'o', 'l', 'd', 'e', 'r'};
    long_entry(root_entry(19), folder, sizeof(folder) / sizeof(*folder), 1, 1, "LONGFO~1   ");
    short_entry(root_entry(20), "LONGFO~1   ", 0x10, 8, 0);
    short_entry(root_entry(21), "EMPTY   TXT", 0x20, 0, 0);
    short_entry(root_entry(26), "HIGH    TXT", 0x20, TEST_HIGH_FILE + 1u, 3);
    for (unsigned i = 22; i < 26; ++i)
    {
        root_entry(i)[0] = 0xe5;
    }
    memcpy(cluster_data(TEST_HIGH_FILE + 1u), "xyz", 3);
    const uint16_t unicode[] = {0x0422, 0x0435, 0x0441, 0x0442, ' ', 0xd83d,
                                0xde00, '.',    't',    'x',    't'};
    long_entry(cluster_data(8), unicode, sizeof(unicode) / sizeof(*unicode), 1, 1, "TEST~1  TXT");
    short_entry(cluster_data(8) + 32, "TEST~1  TXT", 0x20, 9, 3);
    memset(cluster_data(7), 0x31, TEST_SECTOR);
    memset(cluster_data(TEST_HIGH_FILE), 0x72, TEST_SECTOR);
    memcpy(cluster_data(9), "abc", 3);
}

/**
 * @brief Run selected FAT32 and VFAT tests.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for successful assertions.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    if (!strcmp(argv[1], "unicode_boundary"))
    {
        cnor_fs_fat_name_t name;
        char component[260];
        memset(component, 'a', 253);
        memcpy(component + 253, "\xf0\x9f\x98\x80/1", 7);
        const char *path = component;
        CHECK(cnor_fs_fat_name_parse(&path, &name));
        CHECK(name.count == 255 && name.units[253] == 0xd83d && name.units[254] == 0xde00);
        CHECK(!strcmp(path, "1") && !name.short_valid);

        memset(component, 'a', 254);
        memcpy(component + 254, "\xf0\x9f\x98\x80", 5);
        path = component;
        CHECK(!cnor_fs_fat_name_parse(&path, &name) && path == component);
        path = "\xf0\x9f/next";
        const char *original = path;
        CHECK(!cnor_fs_fat_name_parse(&path, &name) && path == original);
        path = "\xef\xbf\xbf";
        CHECK(!cnor_fs_fat_name_parse(&path, &name));
        return 0;
    }
    fixture();
    cnor_fs_ramdisk_t disk;
    CHECK(cnor_fs_ramdisk_init(&disk, media, sizeof(media), TEST_SECTOR, false));
    cnor_fs_fat32_t volume;
    cnor_fs_fat32_slot_t slots[3];
    uint8_t scratch[TEST_SECTOR], data[800];
    if (!strcmp(argv[1], "geometry"))
    {
        CHECK(!cnor_fs_fat16_init(&volume, &disk.block, 0, sizeof(media), slots, 3, scratch,
                                  sizeof(scratch)));
        CHECK(!cnor_fs_fat32_init(&volume, &disk.block, 0, sizeof(media) - 1, slots, 3, scratch,
                                  sizeof(scratch)));
        put32(media + 44, 1);
        CHECK(!cnor_fs_fat32_init(&volume, &disk.block, 0, sizeof(media), slots, 3, scratch,
                                  sizeof(scratch)));
        put32(media + 44, 2);
        put16(media + 42, 1);
        CHECK(!cnor_fs_fat32_init(&volume, &disk.block, 0, sizeof(media), slots, 3, scratch,
                                  sizeof(scratch)));
        put16(media + 42, 0);
        put16(media + 40, 0x0082);
        CHECK(!cnor_fs_fat32_init(&volume, &disk.block, 0, sizeof(media), slots, 3, scratch,
                                  sizeof(scratch)));
        put16(media + 40, 0);
        put32(media + 36, 1);
        CHECK(!cnor_fs_fat32_init(&volume, &disk.block, 0, sizeof(media), slots, 3, scratch,
                                  sizeof(scratch)));
        put32(media + 36, TEST_FAT_SECTORS);
        put32(media + 32, TEST_DATA_SECTOR + 65524u);
        CHECK(!cnor_fs_fat32_init(&volume, &disk.block, 0, sizeof(media), slots, 3, scratch,
                                  sizeof(scratch)));
        return 0;
    }
    if (!strcmp(argv[1], "active"))
    {
        put16(media + 40, 0x81);
        fat_copy(0, 7, 0x0ffffff7u);
    }
    else if (!strcmp(argv[1], "reserved_bits"))
    {
        fat_copy(0, 7, TEST_HIGH_FILE | 0xa0000000u);
        fat_copy(1, 7, TEST_HIGH_FILE | 0x50000000u);
    }
    else if (!strcmp(argv[1], "mirror"))
    {
        fat_copy(1, 7, 0x0fffffffu);
    }
    else if (!strcmp(argv[1], "cycle"))
    {
        fat_entry(TEST_HIGH_ROOT, 2);
    }
    else if (!strcmp(argv[1], "bad_chain"))
    {
        fat_entry(7, 0x0ffffff7u);
    }
    else if (!strcmp(argv[1], "bad_checksum"))
    {
        root_entry(16)[13] ^= 1u;
    }
    else if (!strcmp(argv[1], "bad_ordinal"))
    {
        root_entry(16)[0] = 1;
    }
    else if (!strcmp(argv[1], "bad_padding"))
    {
        put16(root_entry(15) + 30, 'X');
    }
    else if (!strcmp(argv[1], "bad_type"))
    {
        root_entry(17)[12] = 1;
    }
    else if (!strcmp(argv[1], "duplicate"))
    {
        const uint16_t name[] = {'L', 'o', 'n', 'g', ' ', 'n', 'a', 'm', 'e', ' ',
                                 'a', 'c', 'r', 'o', 's', 's', ' ', 'c', 'l', 'u',
                                 's', 't', 'e', 'r', '.', 't', 'x', 't'};
        long_entry(root_entry(22), name, sizeof(name) / sizeof(*name), 3, 3, "OTHER~1 TXT");
        long_entry(root_entry(23), name, sizeof(name) / sizeof(*name), 2, 3, "OTHER~1 TXT");
        long_entry(root_entry(24), name, sizeof(name) / sizeof(*name), 1, 3, "OTHER~1 TXT");
        short_entry(root_entry(25), "OTHER~1 TXT", 0x20, 0, 0);
    }
    if (!strcmp(argv[1], "lfn_limit") || !strcmp(argv[1], "lfn_exact"))
    {
        memset(cluster_data(2), 0, TEST_SECTOR);
        memset(cluster_data(TEST_HIGH_ROOT), 0, TEST_SECTOR);
        uint16_t name[255];
        size_t length = !strcmp(argv[1], "lfn_limit") ? 255u : 13u;
        unsigned total = (unsigned)((length + 12u) / 13u);
        for (size_t i = 0; i < length; ++i)
        {
            name[i] = 'a';
        }
        for (unsigned i = 0; i < total; ++i)
        {
            long_entry(root_entry(i), name, length, total - i, total, "MAXNAM~1TXT");
        }
        short_entry(root_entry(total), "MAXNAM~1TXT", 0x20, 9, 3);
    }
    CHECK(cnor_fs_fat32_init(&volume, &disk.block, 0, sizeof(media), slots, 3, scratch,
                             sizeof(scratch)));
    cnor_fs_vfs_t vfs;
    cnor_fs_vfs_mount_t mount = {0}, *mounts[1];
    cnor_fs_vfs_file_t file = {0};
    CHECK(cnor_fs_vfs_init(&vfs, mounts, 1) && cnor_fs_vfs_mount(&vfs, &mount, "fat", &volume.fs));
    const char *long_path = "/fat/long NAME across CLUSTER.txt";
    const char *alias_path = "/fat/LONGNA~1.TXT";
    size_t actual;
    if (!strcmp(argv[1], "fragment") || !strcmp(argv[1], "active") ||
        !strcmp(argv[1], "reserved_bits"))
    {
        CHECK(cnor_fs_vfs_open(&vfs, long_path, CNOR_FS_READ, &file));
        CHECK(cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 700);
        for (size_t i = 0; i < actual; ++i)
        {
            CHECK(data[i] == (i < TEST_SECTOR ? 0x31 : 0x72));
        }
        CHECK(cnor_fs_vfs_close(&file));
        CHECK(cnor_fs_vfs_open(&vfs, alias_path, CNOR_FS_READ, &file) && cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(argv[1], "high_start"))
    {
        CHECK(cnor_fs_vfs_open(&vfs, "/fat/high.txt", CNOR_FS_READ, &file));
        CHECK(cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 3 &&
              !memcmp(data, "xyz", 3));
        CHECK(cnor_fs_vfs_close(&file));
    }
    else if (!strcmp(argv[1], "lfn_limit") || !strcmp(argv[1], "lfn_exact"))
    {
        char path[5 + 256 + 1];
        memcpy(path, "/fat/", 5);
        size_t length = !strcmp(argv[1], "lfn_limit") ? 255u : 13u;
        memset(path + 5, 'A', length);
        path[5 + length] = 0;
        CHECK(cnor_fs_vfs_open(&vfs, path, CNOR_FS_READ, &file));
        CHECK(cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 3 &&
              !memcmp(data, "abc", 3));
        CHECK(cnor_fs_vfs_close(&file));
        path[5 + length] = 'A';
        path[6 + length] = 0;
        CHECK(!cnor_fs_vfs_open(&vfs, path, CNOR_FS_READ, &file));
    }
    else if (!strcmp(argv[1], "unicode"))
    {
        CHECK(cnor_fs_vfs_open(
            &vfs, "/fat/long folder/\xd0\xa2\xd0\xb5\xd1\x81\xd1\x82 \xf0\x9f\x98\x80.TXT",
            CNOR_FS_READ, &file));
        CHECK(cnor_fs_vfs_read(&file, data, sizeof(data), &actual) && actual == 3 &&
              !memcmp(data, "abc", 3));
        CHECK(cnor_fs_vfs_close(&file));
        CHECK(cnor_fs_vfs_open(&vfs, "/fat/LONGFO~1/TEST~1.TXT", CNOR_FS_READ, &file) &&
              cnor_fs_vfs_close(&file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/fat/long folder/\xc0\xaf", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/fat/long folder/\xed\xa0\x80", CNOR_FS_READ, &file));
        CHECK(!cnor_fs_vfs_open(&vfs, "/fat/long folder/\xf0", CNOR_FS_READ, &file));
    }
    else if (!strcmp(argv[1], "listing"))
    {
        cnor_fs_metadata_t metadata;
        cnor_fs_entry_t entry;
        CHECK(cnor_fs_vfs_stat(&vfs, "/fat", &metadata) &&
              metadata.kind == CNOR_FS_KIND_DIRECTORY && metadata.size == 0);
        CHECK(cnor_fs_vfs_stat(&vfs, "/fat/Long Folder", &metadata) &&
              metadata.kind == CNOR_FS_KIND_DIRECTORY);
        CHECK(cnor_fs_vfs_stat(&vfs, "/fat/high.txt", &metadata) &&
              metadata.kind == CNOR_FS_KIND_FILE && metadata.size == 3);
        CHECK(!cnor_fs_vfs_stat(&vfs, "/fat/missing.txt", &metadata));
        lh_bool_t got = cnor_fs_vfs_readdir(&vfs, "/fat", 0, &entry);
        CHECK(got && !strcmp(entry.name, "Long name across cluster.txt") && entry.length == 28 &&
              entry.metadata.kind == CNOR_FS_KIND_FILE && entry.metadata.size == 700);
        CHECK(cnor_fs_vfs_readdir(&vfs, "/fat", 1, &entry) && !strcmp(entry.name, "Long Folder") &&
              entry.length == 11 && entry.metadata.kind == CNOR_FS_KIND_DIRECTORY);
        CHECK(cnor_fs_vfs_readdir(&vfs, "/fat", 2, &entry) && !strcmp(entry.name, "EMPTY.TXT") &&
              entry.metadata.kind == CNOR_FS_KIND_FILE && entry.metadata.size == 0);
        CHECK(cnor_fs_vfs_readdir(&vfs, "/fat", 3, &entry) && !strcmp(entry.name, "HIGH.TXT") &&
              entry.metadata.kind == CNOR_FS_KIND_FILE && entry.metadata.size == 3);
        CHECK(!cnor_fs_vfs_readdir(&vfs, "/fat", 4, &entry));
        const char *unicode = "\xd0\xa2\xd0\xb5\xd1\x81\xd1\x82 \xf0\x9f\x98\x80.txt";
        CHECK(cnor_fs_vfs_readdir(&vfs, "/fat/Long Folder", 0, &entry) &&
              !strcmp(entry.name, unicode) && entry.length == 17 &&
              entry.metadata.kind == CNOR_FS_KIND_FILE);
        CHECK(!cnor_fs_vfs_readdir(&vfs, "/fat/Long Folder", 1, &entry));
    }
    else
    {
        CHECK(!cnor_fs_vfs_open(&vfs, long_path, CNOR_FS_READ, &file));
        if (!strncmp(argv[1], "bad_", 4) && strcmp(argv[1], "bad_chain"))
        {
            CHECK(cnor_fs_vfs_open(&vfs, alias_path, CNOR_FS_READ, &file) &&
                  cnor_fs_vfs_close(&file));
        }
    }
    CHECK(cnor_fs_vfs_unmount(&mount));
    return 0;
}
