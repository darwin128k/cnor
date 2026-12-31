/**
 * @file
 * @brief GUID partition table header, checksum and extent regressions.
 *
 * The image is assembled by this test from the published layout, so the
 * adapter is never checked against its own writer.
 */
#include "cnor/fs/gpt.h"
#include "cnor/fs/gpt/format.h"
#include "cnor/fs/ramdisk.h"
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
 * @brief Number of logical blocks in the test media.
 */
#define MEDIA_BLOCKS 64u

/**
 * @brief Logical block size of the test media, in bytes.
 */
#define MEDIA_BLOCK 512u

/**
 * @brief Number of partition entries in the test table.
 */
#define ENTRY_COUNT 8u

/**
 * @brief Byte size of one partition entry.
 */
#define ENTRY_SIZE 128u

/**
 * @brief Test media byte storage.
 */
static uint8_t media[MEDIA_BLOCKS * MEDIA_BLOCK];

/**
 * @brief Encode one little-endian fixture value.
 * @param[out] data Destination bytes.
 * @param[in] value Test value.
 * @param[in] size Byte width of the value.
 */
static void
put(uint8_t *data, lh_u64_t value, unsigned size)
{
    for (unsigned i = 0; i < size; ++i)
    {
        data[i] = (uint8_t)(value >> (i * 8u));
    }
}

/**
 * @brief Compute the CRC-32 of a byte range with a clear field.
 * @param[in] data Source bytes.
 * @param[in] size Byte count.
 * @param[in] clear Offset of the field to treat as zero.
 * @param[in] clear_bytes Width of the cleared field.
 * @return Checksum value.
 */
static uint32_t
crc(const uint8_t *data, size_t size, size_t clear, size_t clear_bytes)
{
    uint32_t value = 0xffffffffu;
    for (size_t i = 0; i < size; ++i)
    {
        uint8_t byte = (i >= clear && i < clear + clear_bytes) ? 0u : data[i];
        value ^= byte;
        for (unsigned bit = 0; bit < 8u; ++bit)
        {
            uint32_t mask = (uint32_t)0u - (value & 1u);
            value = (value >> 1u) ^ (0xedb88320u & mask);
        }
    }
    return value ^ 0xffffffffu;
}

/**
 * @brief Write the protective record of a GUID partition table.
 */
static void
protective(void)
{
    uint8_t *block = media;
    block[450] = 0xeeu;
    put(block + 446 + 8, 1u, 4);
    put(block + 446 + 12, MEDIA_BLOCKS - 1u, 4);
    block[510] = 0x55u;
    block[511] = 0xaau;
}

/**
 * @brief Write one header copy without its own checksum.
 * @param[in] index Block index of the copy.
 * @param[in] current Logical block number the copy claims.
 */
static void
header(unsigned index, lh_u64_t current)
{
    uint8_t *block = media + index * MEDIA_BLOCK;
    memset(block, 0, MEDIA_BLOCK);
    memcpy(block, "EFI PART", 8);
    put(block + 8, 0x00010000u, 4);
    put(block + 12, 92u, 4);
    put(block + 24, current, 8);
    put(block + 32, current == 1u ? MEDIA_BLOCKS - 1u : 1u, 8);
    put(block + 40, 34u, 8);
    put(block + 48, MEDIA_BLOCKS - 2u, 8);
    put(block + 72, 2u, 8);
    put(block + 80, ENTRY_COUNT, 4);
    put(block + 84, ENTRY_SIZE, 4);
}

/**
 * @brief Write one partition entry.
 * @param[in] index Entry index.
 * @param[in] first First logical block.
 * @param[in] last Last logical block.
 * @param[in] allocated Whether the entry claims an allocated partition.
 */
static void
entry(unsigned index, lh_u64_t first, lh_u64_t last, lh_bool_t allocated)
{
    uint8_t *record = media + 2u * MEDIA_BLOCK + index * ENTRY_SIZE;
    memset(record, 0, ENTRY_SIZE);
    if (allocated)
    {
        for (unsigned i = 0; i < 16u; ++i)
        {
            record[i] = (uint8_t)(0xa0u + i);
            record[16u + i] = (uint8_t)(0xb0u + i);
        }
    }
    put(record + 32, first, 8);
    put(record + 40, last, 8);
}

/**
 * @brief Store the entry array checksum and refresh both header checksums.
 */
static void
checksums(void)
{
    uint32_t entries = crc(media + 2u * MEDIA_BLOCK, ENTRY_COUNT * ENTRY_SIZE, SIZE_MAX, 0);
    put(media + MEDIA_BLOCK + 88, entries, 4);
    put(media + (MEDIA_BLOCKS - 1u) * MEDIA_BLOCK + 88, entries, 4);
    put(media + MEDIA_BLOCK + 16, crc(media + MEDIA_BLOCK, 92u, 16u, 4u), 4);
    put(media + (MEDIA_BLOCKS - 1u) * MEDIA_BLOCK + 16,
        crc(media + (MEDIA_BLOCKS - 1u) * MEDIA_BLOCK, 92u, 16u, 4u), 4);
}

/**
 * @brief Run selected GUID partition table checks.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for successful assertions.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    protective();
    header(1u, 1u);
    header(MEDIA_BLOCKS - 1u, MEDIA_BLOCKS - 1u);
    for (unsigned i = 0; i < ENTRY_COUNT; ++i)
    {
        entry(i, 0, 0, false);
    }
    entry(0u, 34u, 37u, true);
    entry(1u, 40u, 45u, true);
    checksums();
    cnor_fs_ramdisk_t disk;
    CHECK(cnor_fs_ramdisk_init(&disk, media, sizeof(media), MEDIA_BLOCK, false));
    cnor_fs_gpt_partition_t partition;
    memset(&partition, 0, sizeof(partition));
    cnor_fs_gpt_range_t ranges[ENTRY_COUNT];
    uint8_t scratch[MEDIA_BLOCK];
    memset(ranges, 0, sizeof(ranges));

    if (!strcmp(argv[1], "valid"))
    {
        CHECK(cnor_fs_gpt_read(&disk.block, 0, &partition, ranges, ENTRY_COUNT, scratch,
                               sizeof(scratch)));
        CHECK(partition.base == 34u * MEDIA_BLOCK);
        CHECK(partition.length == 4u * MEDIA_BLOCK);
        CHECK(partition.type[0] == 0xa0u && partition.type[15] == 0xafu);
        CHECK(partition.id[0] == 0xb0u && partition.id[15] == 0xbfu);
        CHECK(cnor_fs_gpt_read(&disk.block, 1, &partition, ranges, ENTRY_COUNT, scratch,
                               sizeof(scratch)));
        CHECK(partition.base == 40u * MEDIA_BLOCK);
        CHECK(partition.length == 6u * MEDIA_BLOCK);
        /* An unallocated entry is never reported as a partition. */
        CHECK(!cnor_fs_gpt_read(&disk.block, 2, &partition, ranges, ENTRY_COUNT, scratch,
                                sizeof(scratch)));
        return 0;
    }
    else if (!strcmp(argv[1], "unused"))
    {
        CHECK(!cnor_fs_gpt_read(&disk.block, 2, &partition, ranges, ENTRY_COUNT, scratch,
                                sizeof(scratch)));
        /* An allocated entry stays readable when a later entry is unused. */
        CHECK(cnor_fs_gpt_read(&disk.block, 0, &partition, ranges, ENTRY_COUNT, scratch,
                               sizeof(scratch)));
        return 0;
    }
    else if (!strcmp(argv[1], "index"))
    {
        CHECK(!cnor_fs_gpt_read(&disk.block, ENTRY_COUNT, &partition, ranges, ENTRY_COUNT, scratch,
                                sizeof(scratch)));
        return 0;
    }
    else if (!strcmp(argv[1], "range_capacity"))
    {
        CHECK(!cnor_fs_gpt_read(&disk.block, 0, &partition, ranges, 0, scratch, sizeof(scratch)));
        return 0;
    }
    else if (!strcmp(argv[1], "protective"))
    {
        media[450] = 0x83u;
    }
    else if (!strcmp(argv[1], "protective_signature"))
    {
        media[510] = 0u;
    }
    else if (!strcmp(argv[1], "signature"))
    {
        media[MEDIA_BLOCK] = 'X';
    }
    else if (!strcmp(argv[1], "revision"))
    {
        put(media + MEDIA_BLOCK + 8, 0x00020000u, 4);
    }
    else if (!strcmp(argv[1], "header_crc"))
    {
        media[MEDIA_BLOCK + 40] ^= 0x01u;
    }
    else if (!strcmp(argv[1], "entries_crc"))
    {
        media[2u * MEDIA_BLOCK + 32] ^= 0x01u;
    }
    else if (!strcmp(argv[1], "backup_crc"))
    {
        media[(MEDIA_BLOCKS - 1u) * MEDIA_BLOCK + 40] ^= 0x01u;
    }
    else if (!strcmp(argv[1], "backup_missing"))
    {
        put(media + MEDIA_BLOCK + 32, 0u, 8);
    }
    else if (!strcmp(argv[1], "overlap"))
    {
        entry(1u, 36u, 45u, true);
        checksums();
    }
    else if (!strcmp(argv[1], "bounds"))
    {
        entry(0u, 34u, MEDIA_BLOCKS + 4u, true);
        checksums();
    }
    else if (!strcmp(argv[1], "unordered"))
    {
        entry(0u, 45u, 37u, true);
        checksums();
    }
    else if (!strcmp(argv[1], "unused_extent"))
    {
        uint8_t *record = media + 2u * MEDIA_BLOCK + 2u * ENTRY_SIZE;
        memset(record, 0, ENTRY_SIZE);
        put(record + 32, 34u, 8);
        put(record + 40, 35u, 8);
        checksums();
    }
    else if (!strcmp(argv[1], "scratch"))
    {
        CHECK(!cnor_fs_gpt_read(&disk.block, 0, &partition, ranges, ENTRY_COUNT, scratch,
                                MEDIA_BLOCK - 1u));
        return 0;
    }
    else
    {
        return 2;
    }
    CHECK(!cnor_fs_gpt_read(&disk.block, 0, &partition, ranges, ENTRY_COUNT, scratch,
                            sizeof(scratch)));
    CHECK(partition.base == 0 && partition.length == 0);
    return 0;
}
