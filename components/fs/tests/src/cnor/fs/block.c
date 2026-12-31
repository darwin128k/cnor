/**
 * @file
 * @brief Hosted block geometry, range checking and partial-sector tests.
 */
#include "cnor/fs/block/bytes.h"
#include "cnor/fs/ramdisk.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Return a failing test result at the assertion site.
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
 * @brief Execute a selected block or RAM disk test.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for success, one for assertion failure, two for unknown case.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    uint8_t media[64], scratch[16], buffer[32], source[32];
    memset(media, 0x55, sizeof(media));
    memset(source, 0x91, sizeof(source));
    cnor_fs_ramdisk_t disk;
    CHECK(cnor_fs_ramdisk_init(&disk, media, sizeof(media), 16, true));
    lh_u64_t capacity = 0;
    CHECK(cnor_fs_block_capacity(&disk.block, &capacity) && capacity == sizeof(media));
    if (!strcmp(argv[1], "geometry"))
    {
        CHECK(!cnor_fs_ramdisk_init(&disk, media, sizeof(media), 12, true));
        CHECK(!cnor_fs_ramdisk_init(&disk, media, 63, 16, true));
        CHECK(!cnor_fs_ramdisk_init(&disk, media, 0, 16, true));
        cnor_fs_block_t malformed = disk.block;
        malformed.geometry.count = UINT64_MAX;
        CHECK(!cnor_fs_block_capacity(&malformed, &capacity) && capacity == sizeof(media));
        malformed.geometry.count = 4;
        malformed.geometry.bytes = 3;
        CHECK(!cnor_fs_block_capacity(&malformed, &capacity));
    }
    else if (!strcmp(argv[1], "blocks"))
    {
        CHECK(cnor_fs_block_write(&disk.block, 1, 2, source, sizeof(source)));
        CHECK(cnor_fs_block_read(&disk.block, 1, 2, buffer, sizeof(buffer)));
        CHECK(!memcmp(source, buffer, sizeof(source)) && media[15] == 0x55 && media[48] == 0x55);
        CHECK(cnor_fs_block_flush(&disk.block));
    }
    else if (!strcmp(argv[1], "invalid"))
    {
        CHECK(!cnor_fs_block_write(&disk.block, 4, 1, source, sizeof(source)));
        CHECK(!cnor_fs_block_write(&disk.block, 3, 2, source, sizeof(source)));
        CHECK(!cnor_fs_block_read(&disk.block, UINT64_MAX, 1, buffer, sizeof(buffer)));
        CHECK(!cnor_fs_block_write(&disk.block, 1, 2, source, 31));
        CHECK(!cnor_fs_block_read(&disk.block, 0, 0, buffer, sizeof(buffer)));
        for (size_t i = 0; i < sizeof(media); ++i)
        {
            CHECK(media[i] == 0x55);
        }
    }
    else if (!strcmp(argv[1], "partial"))
    {
        CHECK(cnor_fs_block_bytes_write(&disk.block, 11, source, 30, scratch, sizeof(scratch)));
        CHECK(cnor_fs_block_bytes_read(&disk.block, 11, buffer, 30, scratch, sizeof(scratch)));
        CHECK(!memcmp(source, buffer, 30));
        for (size_t i = 0; i < sizeof(media); ++i)
        {
            CHECK(media[i] == (i >= 11 && i < 41 ? 0x91 : 0x55));
        }
    }
    else if (!strcmp(argv[1], "byte_bounds"))
    {
        CHECK(!cnor_fs_block_bytes_write(&disk.block, 63, source, 2, scratch, sizeof(scratch)));
        CHECK(!cnor_fs_block_bytes_write(&disk.block, UINT64_MAX, source, 1, scratch,
                                         sizeof(scratch)));
        CHECK(!cnor_fs_block_bytes_write(&disk.block, 1, source, 1, scratch, 15));
        CHECK(cnor_fs_block_bytes_read(&disk.block, 64, NULL, 0, NULL, 0));
        CHECK(!cnor_fs_block_bytes_read(&disk.block, 65, NULL, 0, NULL, 0));
        CHECK(media[1] == 0x55 && media[63] == 0x55);
    }
    else if (!strcmp(argv[1], "readonly"))
    {
        CHECK(cnor_fs_ramdisk_init(&disk, media, sizeof(media), 16, false));
        CHECK(cnor_fs_block_read(&disk.block, 0, 1, buffer, sizeof(buffer)));
        CHECK(!cnor_fs_block_write(&disk.block, 0, 1, source, sizeof(source)));
        CHECK(!cnor_fs_block_bytes_write(&disk.block, 1, source, 1, scratch, sizeof(scratch)));
        CHECK(media[0] == 0x55 && media[1] == 0x55);
    }
    else
    {
        return 2;
    }
    return 0;
}
