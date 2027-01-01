/**
 * @file
 * @brief Hosted block geometry, range checking and partial-sector tests.
 */
#include "cnor/fs/block/bytes.h"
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
 * @brief Execute a selected block or RAM disk test.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    lh_u8_t media[64], scratch[16], buffer[32], source[32];
    memset(media, 0x55, sizeof(media));
    memset(source, 0x91, sizeof(source));
    cnor_fs_ramdisk_t disk;
    lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), 16, true));
    lh_u64_t capacity = 0;
    lh_test_require(test,
                    cnor_fs_block_capacity(&disk.block, &capacity) && capacity == sizeof(media));
    if (!strcmp(selected, "geometry"))
    {
        lh_test_require(test, !cnor_fs_ramdisk_init(&disk, media, sizeof(media), 12, true));
        lh_test_require(test, !cnor_fs_ramdisk_init(&disk, media, 63, 16, true));
        lh_test_require(test, !cnor_fs_ramdisk_init(&disk, media, 0, 16, true));
        cnor_fs_block_t malformed = disk.block;
        malformed.geometry.count = UINT64_MAX;
        lh_test_require(test, !cnor_fs_block_capacity(&malformed, &capacity) &&
                                  capacity == sizeof(media));
        malformed.geometry.count = 4;
        malformed.geometry.bytes = 3;
        lh_test_require(test, !cnor_fs_block_capacity(&malformed, &capacity));
    }
    else if (!strcmp(selected, "blocks"))
    {
        lh_test_require(test, cnor_fs_block_write(&disk.block, 1, 2, source, sizeof(source)));
        lh_test_require(test, cnor_fs_block_read(&disk.block, 1, 2, buffer, sizeof(buffer)));
        lh_test_require(test, !memcmp(source, buffer, sizeof(source)) && media[15] == 0x55 &&
                                  media[48] == 0x55);
        lh_test_require(test, cnor_fs_block_flush(&disk.block));
    }
    else if (!strcmp(selected, "invalid"))
    {
        lh_test_require(test, !cnor_fs_block_write(&disk.block, 4, 1, source, sizeof(source)));
        lh_test_require(test, !cnor_fs_block_write(&disk.block, 3, 2, source, sizeof(source)));
        lh_test_require(test,
                        !cnor_fs_block_read(&disk.block, UINT64_MAX, 1, buffer, sizeof(buffer)));
        lh_test_require(test, !cnor_fs_block_write(&disk.block, 1, 2, source, 31));
        lh_test_require(test, !cnor_fs_block_read(&disk.block, 0, 0, buffer, sizeof(buffer)));
        for (lh_usize_t i = 0; i < sizeof(media); ++i)
        {
            lh_test_require(test, media[i] == 0x55);
        }
    }
    else if (!strcmp(selected, "partial"))
    {
        lh_test_require(
            test, cnor_fs_block_bytes_write(&disk.block, 11, source, 30, scratch, sizeof(scratch)));
        lh_test_require(
            test, cnor_fs_block_bytes_read(&disk.block, 11, buffer, 30, scratch, sizeof(scratch)));
        lh_test_require(test, !memcmp(source, buffer, 30));
        for (lh_usize_t i = 0; i < sizeof(media); ++i)
        {
            lh_test_require(test, media[i] == (i >= 11 && i < 41 ? 0x91 : 0x55));
        }
    }
    else if (!strcmp(selected, "byte_bounds"))
    {
        lh_test_require(
            test, !cnor_fs_block_bytes_write(&disk.block, 63, source, 2, scratch, sizeof(scratch)));
        lh_test_require(test, !cnor_fs_block_bytes_write(&disk.block, UINT64_MAX, source, 1,
                                                         scratch, sizeof(scratch)));
        lh_test_require(test, !cnor_fs_block_bytes_write(&disk.block, 1, source, 1, scratch, 15));
        lh_test_require(test, cnor_fs_block_bytes_read(&disk.block, 64, NULL, 0, NULL, 0));
        lh_test_require(test, !cnor_fs_block_bytes_read(&disk.block, 65, NULL, 0, NULL, 0));
        lh_test_require(test, media[1] == 0x55 && media[63] == 0x55);
    }
    else if (!strcmp(selected, "readonly"))
    {
        lh_test_require(test, cnor_fs_ramdisk_init(&disk, media, sizeof(media), 16, false));
        lh_test_require(test, cnor_fs_block_read(&disk.block, 0, 1, buffer, sizeof(buffer)));
        lh_test_require(test, !cnor_fs_block_write(&disk.block, 0, 1, source, sizeof(source)));
        lh_test_require(
            test, !cnor_fs_block_bytes_write(&disk.block, 1, source, 1, scratch, sizeof(scratch)));
        lh_test_require(test, media[0] == 0x55 && media[1] == 0x55);
    }
    else
    {
        lh_test_require(test, !"a known case");
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.block", "geometry", run_case),
    lh_test_entry_initializer("fs.block", "blocks", run_case),
    lh_test_entry_initializer("fs.block", "invalid", run_case),
    lh_test_entry_initializer("fs.block", "partial", run_case),
    lh_test_entry_initializer("fs.block", "byte_bounds", run_case),
    lh_test_entry_initializer("fs.block", "readonly", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
