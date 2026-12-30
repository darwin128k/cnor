/**
 * @file
 * @brief Primary partition extent, overlap and invalid-media regressions.
 */
#include "adapters/storage/mbr/mbr.h"
#include "adapters/storage/mbr/format.h"
#include "adapters/storage/ramdisk/ramdisk.h"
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
 * @brief Test media byte storage, independent of logical sector size.
 */
static uint8_t media[64u * 4096u];

/**
 * @brief Encode one little-endian fixture double word.
 * @param[out] data Four destination bytes.
 * @param[in] value Test value.
 */
static void
put32(uint8_t *data, uint32_t value)
{
    for (unsigned i = 0; i < 4; ++i)
    {
        data[i] = (uint8_t)(value >> (i * 8u));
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
entry(unsigned index, uint8_t type, uint32_t first, uint32_t count)
{
    uint8_t *record = media + 446 + index * 16;
    memset(record, 0, 16);
    record[4] = type;
    put32(record + 8, first);
    put32(record + 12, count);
}

/**
 * @brief Run selected MBR checks.
 * @param[in] argc Argument count.
 * @param[in] argv Test selector.
 * @return Zero for successful assertions.
 */
int
main(int argc, char **argv)
{
    CHECK(argc == 2);
    entry(0, 0x0c, 2, 20);
    entry(1, 0x83, 22, 10);
    media[510] = 0x55;
    media[511] = 0xaa;
    cnor_ramdisk_t disk;
    uint32_t bytes = !strcmp(argv[1], "large") ? 4096u : 512u;
    CHECK(cnor_ramdisk_init(&disk, media, sizeof(media), bytes, false));
    cnor_mbr_partition_t partition = {99, 99, 99};
    uint8_t scratch[4096];
    if (!strcmp(argv[1], "valid") || !strcmp(argv[1], "large"))
    {
        CHECK(cnor_mbr_read(&disk.block, 0, &partition, scratch, sizeof(scratch)));
        CHECK(partition.type == 0x0c && partition.base == 2u * bytes &&
              partition.length == 20u * bytes);
        CHECK(cnor_mbr_read(&disk.block, 1, &partition, scratch, sizeof(scratch)));
        CHECK(partition.type == 0x83 && partition.base == 22u * bytes);
        CHECK(!cnor_mbr_read(&disk.block, 2, &partition, scratch, sizeof(scratch)));
        CHECK(partition.type == 0x83);
        return 0;
    }
    if (!strcmp(argv[1], "signature"))
    {
        media[511] = 0;
    }
    else if (!strcmp(argv[1], "overlap"))
    {
        entry(1, 0x83, 21, 10);
    }
    else if (!strcmp(argv[1], "bounds"))
    {
        entry(1, 0x83, UINT32_MAX, UINT32_MAX);
    }
    else if (!strcmp(argv[1], "empty"))
    {
        entry(1, 0, 10, 4);
    }
    else if (!strcmp(argv[1], "container"))
    {
        entry(0, 0xee, 2, 20);
    }
    else if (!strcmp(argv[1], "bootflag"))
    {
        media[446] = 1;
    }
    else if (!strcmp(argv[1], "scratch"))
    {
        CHECK(!cnor_mbr_read(&disk.block, 0, &partition, scratch, 511));
        CHECK(partition.base == 99);
        return 0;
    }
    else
    {
        return 2;
    }
    CHECK(!cnor_mbr_read(&disk.block, 0, &partition, scratch, sizeof(scratch)));
    CHECK(partition.type == 99 && partition.base == 99 && partition.length == 99);
    return 0;
}
