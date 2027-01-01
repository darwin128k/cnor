/**
 * @file
 * @brief Primary partition extent, overlap and invalid-media regressions.
 */
#include "cnor/fs/mbr.h"
#include "cnor/fs/mbr/format.h"
#include "cnor/fs/ramdisk.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Test media byte storage, independent of logical sector size.
 */
static lh_u8_t media[64u * 4096u];

/**
 * @brief Encode one little-endian fixture double word.
 * @param[out] data Four destination bytes.
 * @param[in] value Test value.
 */
static void
put32(lh_u8_t *data, lh_u32_t value)
{
    for (unsigned i = 0; i < 4; ++i)
    {
        data[i] = (lh_u8_t)(value >> (i * 8u));
    }
}

/**
 * @brief Write one fixture record.
 * @param[in] index Primary entry index.
 * @param[in] type Partition type.
 * @param[in] first Starting sector.
 * @param[in] count Sector count.
 */
static void
entry(unsigned index, lh_u8_t type, lh_u32_t first, lh_u32_t count)
{
    lh_u8_t *record = media + 446 + index * 16;
    memset(record, 0, 16);
    record[4] = type;
    put32(record + 8, first);
    put32(record + 12, count);
}

/**
 * @brief Run selected MBR checks.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    entry(0, 0x0c, 2, 20);
    entry(1, 0x83, 22, 10);
    media[510] = 0x55;
    media[511] = 0xaa;
    cnor_fs_ramdisk_t disk;
    lh_u32_t bytes = !strcmp(selected, "large") ? 4096u : 512u;
    lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), bytes, false));
    cnor_fs_mbr_partition_t partition = {99, 99, 99};
    lh_u8_t scratch[4096];
    if (!strcmp(selected, "valid") || !strcmp(selected, "large"))
    {
        lh_test_require(test,
                        cnor_fs_mbr_read(&disk.block, 0, &partition, scratch, sizeof(scratch)));
        lh_test_require(test, partition.type == 0x0c && partition.base == 2u * bytes &&
                                  partition.length == 20u * bytes);
        lh_test_require(test,
                        cnor_fs_mbr_read(&disk.block, 1, &partition, scratch, sizeof(scratch)));
        lh_test_require(test, partition.type == 0x83 && partition.base == 22u * bytes);
        lh_test_require(test,
                        !cnor_fs_mbr_read(&disk.block, 2, &partition, scratch, sizeof(scratch)));
        lh_test_require(test, partition.type == 0x83);
        return;
    }
    if (!strcmp(selected, "signature"))
    {
        media[511] = 0;
    }
    else if (!strcmp(selected, "overlap"))
    {
        entry(1, 0x83, 21, 10);
    }
    else if (!strcmp(selected, "bounds"))
    {
        entry(1, 0x83, UINT32_MAX, UINT32_MAX);
    }
    else if (!strcmp(selected, "empty"))
    {
        entry(1, 0, 10, 4);
    }
    else if (!strcmp(selected, "container"))
    {
        entry(0, 0xee, 2, 20);
    }
    else if (!strcmp(selected, "bootflag"))
    {
        media[446] = 1;
    }
    else if (!strcmp(selected, "scratch"))
    {
        lh_test_require(test, !cnor_fs_mbr_read(&disk.block, 0, &partition, scratch, 511));
        lh_test_require(test, partition.base == 99);
        return;
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
    lh_test_require(test, !cnor_fs_mbr_read(&disk.block, 0, &partition, scratch, sizeof(scratch)));
    lh_test_require(test, partition.type == 99 && partition.base == 99 && partition.length == 99);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.mbr", "valid", run_case),
    lh_test_entry_initializer("fs.mbr", "large", run_case),
    lh_test_entry_initializer("fs.mbr", "signature", run_case),
    lh_test_entry_initializer("fs.mbr", "overlap", run_case),
    lh_test_entry_initializer("fs.mbr", "bounds", run_case),
    lh_test_entry_initializer("fs.mbr", "empty", run_case),
    lh_test_entry_initializer("fs.mbr", "container", run_case),
    lh_test_entry_initializer("fs.mbr", "bootflag", run_case),
    lh_test_entry_initializer("fs.mbr", "scratch", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
