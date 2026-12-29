/**
 * @file
 * @brief Validated volume geometry and bounded byte access.
 */
#include "adapters/storage/fat16/layout.h"
#include "adapters/storage/fat16/format.h"
#include "cnor/block/bytes.h"

uint16_t
cnor_fat16_word(const uint8_t *data)
{
    return (uint16_t)((uint16_t)data[0] | ((uint16_t)data[1] << CNOR_FAT16_BYTE_SHIFT));
}

uint32_t
cnor_fat16_dword(const uint8_t *data)
{
    return (uint32_t)cnor_fat16_word(data) | ((uint32_t)cnor_fat16_word(data + sizeof(uint16_t))
                                              << (CNOR_FAT16_BYTE_SHIFT * sizeof(uint16_t)));
}

bool
cnor_fat16_read_bytes(const cnor_fat16_t *volume, uint64_t offset, uint8_t *data, size_t size)
{
    return offset <= volume->length && size <= volume->length - offset &&
           cnor_block_bytes_read(volume->block, volume->base + offset, data, size, volume->scratch,
                                 volume->scratch_size);
}

bool
cnor_fat16_geometry(cnor_fat16_t *volume)
{
    uint8_t boot[CNOR_FAT16_BOOT_BYTES];
    if (!cnor_fat16_read_bytes(volume, 0, boot, sizeof(boot)) ||
        cnor_fat16_word(boot + CNOR_FAT16_SIGNATURE_OFFSET) != CNOR_FAT16_SIGNATURE)
    {
        return false;
    }
    uint32_t sector = cnor_fat16_word(boot + CNOR_FAT16_SECTOR_OFFSET);
    uint32_t cluster = boot[CNOR_FAT16_CLUSTER_OFFSET];
    uint32_t reserved = cnor_fat16_word(boot + CNOR_FAT16_RESERVED_OFFSET);
    uint32_t copies = boot[CNOR_FAT16_COPIES_OFFSET];
    uint32_t root = cnor_fat16_word(boot + CNOR_FAT16_ROOT_OFFSET);
    uint32_t fat = cnor_fat16_word(boot + CNOR_FAT16_FAT_OFFSET);
    uint32_t total16 = cnor_fat16_word(boot + CNOR_FAT16_TOTAL16_OFFSET);
    uint32_t total32 = cnor_fat16_dword(boot + CNOR_FAT16_TOTAL32_OFFSET);
    uint32_t total = total16 ? total16 : total32;
    uint32_t sector_shift;
    uint32_t cluster_shift;
    if (sector < CNOR_FAT16_SECTOR_MIN || sector > CNOR_FAT16_SECTOR_MAX ||
        !cnor_block_shift(sector, &sector_shift) || cluster > CNOR_FAT16_CLUSTER_SECTORS_MAX ||
        !cnor_block_shift(cluster, &cluster_shift) ||
        (sector << cluster_shift) > CNOR_FAT16_CLUSTER_BYTES_MAX || !reserved || !copies || !root ||
        !fat || !total || (total16 && total32) ||
        ((uint64_t)total << sector_shift) > volume->length)
    {
        return false;
    }
    uint32_t root_bytes = root * CNOR_FAT16_ENTRY_BYTES;
    uint32_t root_sectors = (root_bytes + sector - 1u) >> sector_shift;
    uint32_t first_root = reserved + copies * fat;
    uint32_t first_data = first_root + root_sectors;
    if (first_data >= total)
    {
        return false;
    }
    uint32_t clusters = (total - first_data) >> cluster_shift;
    uint32_t fat_bytes = fat << sector_shift;
    if (clusters < CNOR_FAT16_CLUSTERS_MIN || clusters >= CNOR_FAT16_CLUSTERS_LIMIT ||
        (clusters + CNOR_FAT16_FAT_RESERVED) * CNOR_FAT16_FAT_ENTRY_BYTES > fat_bytes)
    {
        return false;
    }
    volume->length = (uint64_t)total << sector_shift;
    volume->geometry.fat = (uint64_t)reserved << sector_shift;
    volume->geometry.fat_bytes = fat_bytes;
    volume->geometry.copies = copies;
    volume->geometry.root = (uint64_t)first_root << sector_shift;
    volume->geometry.root_entries = root;
    volume->geometry.data = (uint64_t)first_data << sector_shift;
    volume->geometry.clusters = clusters;
    volume->geometry.cluster_shift = sector_shift + cluster_shift;
    volume->geometry.cluster_bytes = sector << cluster_shift;
    return true;
}
