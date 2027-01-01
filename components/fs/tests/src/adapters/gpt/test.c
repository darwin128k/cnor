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
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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
static lh_u8_t media[MEDIA_BLOCKS * MEDIA_BLOCK];

/**
 * @brief Encode one little-endian fixture value.
 * @param[out] data Destination bytes.
 * @param[in] value Test value.
 * @param[in] size Byte width of the value.
 */
static void
put(lh_u8_t *data, lh_u64_t value, unsigned size)
{
    for (unsigned i = 0; i < size; ++i)
    {
        data[i] = (lh_u8_t)(value >> (i * 8u));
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
static lh_u32_t
crc(const lh_u8_t *data, lh_usize_t size, lh_usize_t clear, lh_usize_t clear_bytes)
{
    lh_u32_t value = 0xffffffffu;
    for (lh_usize_t i = 0; i < size; ++i)
    {
        lh_u8_t byte = (i >= clear && i < clear + clear_bytes) ? 0u : data[i];
        value ^= byte;
        for (unsigned bit = 0; bit < 8u; ++bit)
        {
            lh_u32_t mask = (lh_u32_t)0u - (value & 1u);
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
    lh_u8_t *block = media;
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
    lh_u8_t *block = media + index * MEDIA_BLOCK;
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
    lh_u8_t *record = media + 2u * MEDIA_BLOCK + index * ENTRY_SIZE;
    memset(record, 0, ENTRY_SIZE);
    if (allocated)
    {
        for (unsigned i = 0; i < 16u; ++i)
        {
            record[i] = (lh_u8_t)(0xa0u + i);
            record[16u + i] = (lh_u8_t)(0xb0u + i);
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
    lh_u32_t entries = crc(media + 2u * MEDIA_BLOCK, ENTRY_COUNT * ENTRY_SIZE, SIZE_MAX, 0);
    put(media + MEDIA_BLOCK + 88, entries, 4);
    put(media + (MEDIA_BLOCKS - 1u) * MEDIA_BLOCK + 88, entries, 4);
    put(media + MEDIA_BLOCK + 16, crc(media + MEDIA_BLOCK, 92u, 16u, 4u), 4);
    put(media + (MEDIA_BLOCKS - 1u) * MEDIA_BLOCK + 16,
        crc(media + (MEDIA_BLOCKS - 1u) * MEDIA_BLOCK, 92u, 16u, 4u), 4);
}

/**
 * @brief Run selected GUID partition table checks.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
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
    lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), MEDIA_BLOCK, false));
    cnor_fs_gpt_partition_t partition;
    memset(&partition, 0, sizeof(partition));
    cnor_fs_gpt_range_t ranges[ENTRY_COUNT];
    lh_u8_t scratch[MEDIA_BLOCK];
    memset(ranges, 0, sizeof(ranges));

    if (!strcmp(selected, "valid"))
    {
        lh_test_require(test, cnor_fs_gpt_read(&disk.block, 0, &partition, ranges, ENTRY_COUNT,
                                               scratch, sizeof(scratch)));
        lh_test_require(test, partition.base == 34u * MEDIA_BLOCK);
        lh_test_require(test, partition.length == 4u * MEDIA_BLOCK);
        lh_test_require(test, partition.type[0] == 0xa0u && partition.type[15] == 0xafu);
        lh_test_require(test, partition.id[0] == 0xb0u && partition.id[15] == 0xbfu);
        lh_test_require(test, cnor_fs_gpt_read(&disk.block, 1, &partition, ranges, ENTRY_COUNT,
                                               scratch, sizeof(scratch)));
        lh_test_require(test, partition.base == 40u * MEDIA_BLOCK);
        lh_test_require(test, partition.length == 6u * MEDIA_BLOCK);
        /* An unallocated entry is never reported as a partition. */
        lh_test_require(test, !cnor_fs_gpt_read(&disk.block, 2, &partition, ranges, ENTRY_COUNT,
                                                scratch, sizeof(scratch)));
        return;
    }
    else if (!strcmp(selected, "unused"))
    {
        lh_test_require(test, !cnor_fs_gpt_read(&disk.block, 2, &partition, ranges, ENTRY_COUNT,
                                                scratch, sizeof(scratch)));
        /* An allocated entry stays readable when a later entry is unused. */
        lh_test_require(test, cnor_fs_gpt_read(&disk.block, 0, &partition, ranges, ENTRY_COUNT,
                                               scratch, sizeof(scratch)));
        return;
    }
    else if (!strcmp(selected, "index"))
    {
        lh_test_require(test, !cnor_fs_gpt_read(&disk.block, ENTRY_COUNT, &partition, ranges,
                                                ENTRY_COUNT, scratch, sizeof(scratch)));
        return;
    }
    else if (!strcmp(selected, "range_capacity"))
    {
        lh_test_require(test, !cnor_fs_gpt_read(&disk.block, 0, &partition, ranges, 0, scratch,
                                                sizeof(scratch)));
        return;
    }
    else if (!strcmp(selected, "protective"))
    {
        media[450] = 0x83u;
    }
    else if (!strcmp(selected, "protective_signature"))
    {
        media[510] = 0u;
    }
    else if (!strcmp(selected, "signature"))
    {
        media[MEDIA_BLOCK] = 'X';
    }
    else if (!strcmp(selected, "revision"))
    {
        put(media + MEDIA_BLOCK + 8, 0x00020000u, 4);
    }
    else if (!strcmp(selected, "header_crc"))
    {
        media[MEDIA_BLOCK + 40] ^= 0x01u;
    }
    else if (!strcmp(selected, "entries_crc"))
    {
        media[2u * MEDIA_BLOCK + 32] ^= 0x01u;
    }
    else if (!strcmp(selected, "backup_crc"))
    {
        media[(MEDIA_BLOCKS - 1u) * MEDIA_BLOCK + 40] ^= 0x01u;
    }
    else if (!strcmp(selected, "backup_missing"))
    {
        put(media + MEDIA_BLOCK + 32, 0u, 8);
    }
    else if (!strcmp(selected, "overlap"))
    {
        entry(1u, 36u, 45u, true);
        checksums();
    }
    else if (!strcmp(selected, "bounds"))
    {
        entry(0u, 34u, MEDIA_BLOCKS + 4u, true);
        checksums();
    }
    else if (!strcmp(selected, "unordered"))
    {
        entry(0u, 45u, 37u, true);
        checksums();
    }
    else if (!strcmp(selected, "unused_extent"))
    {
        lh_u8_t *record = media + 2u * MEDIA_BLOCK + 2u * ENTRY_SIZE;
        memset(record, 0, ENTRY_SIZE);
        put(record + 32, 34u, 8);
        put(record + 40, 35u, 8);
        checksums();
    }
    else if (!strcmp(selected, "scratch"))
    {
        lh_test_require(test, !cnor_fs_gpt_read(&disk.block, 0, &partition, ranges, ENTRY_COUNT,
                                                scratch, MEDIA_BLOCK - 1u));
        return;
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    lh_test_require(test, !cnor_fs_gpt_read(&disk.block, 0, &partition, ranges, ENTRY_COUNT,
                                            scratch, sizeof(scratch)));
    lh_test_require(test, partition.base == 0 && partition.length == 0);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.gpt", "valid", run_case),
    lh_test_entry_initializer("fs.gpt", "unused", run_case),
    lh_test_entry_initializer("fs.gpt", "index", run_case),
    lh_test_entry_initializer("fs.gpt", "range_capacity", run_case),
    lh_test_entry_initializer("fs.gpt", "protective", run_case),
    lh_test_entry_initializer("fs.gpt", "protective_signature", run_case),
    lh_test_entry_initializer("fs.gpt", "signature", run_case),
    lh_test_entry_initializer("fs.gpt", "revision", run_case),
    lh_test_entry_initializer("fs.gpt", "header_crc", run_case),
    lh_test_entry_initializer("fs.gpt", "entries_crc", run_case),
    lh_test_entry_initializer("fs.gpt", "backup_crc", run_case),
    lh_test_entry_initializer("fs.gpt", "backup_missing", run_case),
    lh_test_entry_initializer("fs.gpt", "overlap", run_case),
    lh_test_entry_initializer("fs.gpt", "bounds", run_case),
    lh_test_entry_initializer("fs.gpt", "unordered", run_case),
    lh_test_entry_initializer("fs.gpt", "unused_extent", run_case),
    lh_test_entry_initializer("fs.gpt", "scratch", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
