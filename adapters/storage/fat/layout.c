/**
 * @file
 * @brief Validated volume geometry and bounded byte access.
 */
#include "adapters/storage/fat/layout.h"
#include "adapters/storage/fat/format.h"
#include "cnor/block/bytes.h"

uint16_t
cnor_fat_word(const uint8_t *data)
{
    return (uint16_t)((uint16_t)data[0] | ((uint16_t)data[1] << CNOR_FAT_BYTE_SHIFT));
}

uint32_t
cnor_fat_dword(const uint8_t *data)
{
    return (uint32_t)cnor_fat_word(data) | ((uint32_t)cnor_fat_word(data + sizeof(uint16_t))
                                            << (CNOR_FAT_BYTE_SHIFT * sizeof(uint16_t)));
}

bool
cnor_fat_read_bytes(const cnor_fat_t *volume, uint64_t offset, uint8_t *data, size_t size)
{
    return offset <= volume->length && size <= volume->length - offset &&
           cnor_block_bytes_read(volume->block, volume->base + offset, data, size, volume->scratch,
                                 volume->scratch_size);
}

bool
cnor_fat_geometry(cnor_fat_t *volume)
{
    uint8_t boot[CNOR_FAT_BOOT_BYTES];
    if (!cnor_fat_read_bytes(volume, 0, boot, sizeof(boot)) ||
        cnor_fat_word(boot + CNOR_FAT_SIGNATURE_OFFSET) != CNOR_FAT_SIGNATURE)
    {
        return false;
    }
    uint32_t sector = cnor_fat_word(boot + CNOR_FAT_SECTOR_OFFSET);
    uint32_t cluster = boot[CNOR_FAT_CLUSTER_OFFSET];
    uint32_t reserved = cnor_fat_word(boot + CNOR_FAT_RESERVED_OFFSET);
    uint32_t copies = boot[CNOR_FAT_COPIES_OFFSET];
    uint32_t root = cnor_fat_word(boot + CNOR_FAT_ROOT_OFFSET);
    uint32_t fat16 = cnor_fat_word(boot + CNOR_FAT_FAT_OFFSET);
    uint32_t total16 = cnor_fat_word(boot + CNOR_FAT_TOTAL16_OFFSET);
    uint32_t total32 = cnor_fat_dword(boot + CNOR_FAT_TOTAL32_OFFSET);
    uint32_t total = total16 ? total16 : total32;
    uint32_t sector_shift;
    uint32_t cluster_shift;
    bool wide = volume->kind == CNOR_FAT_KIND_32;
    uint32_t fat = fat16;
    uint32_t root_cluster = 0;
    uint32_t active = 0;
    uint32_t checked_copies = copies;
    if (wide)
    {
        fat = cnor_fat_dword(boot + CNOR_FAT_FAT32_OFFSET);
        root_cluster = cnor_fat_dword(boot + CNOR_FAT_ROOT_CLUSTER_OFFSET);
        uint16_t flags = cnor_fat_word(boot + CNOR_FAT_FLAGS_OFFSET);
        if (fat16 || root || total16 || cnor_fat_word(boot + CNOR_FAT_VERSION_OFFSET) ||
            (flags & CNOR_FAT_FAT32_FLAGS_RESERVED))
        {
            return false;
        }
        if (flags & CNOR_FAT_FAT32_SINGLE)
        {
            active = flags & CNOR_FAT_FAT32_ACTIVE;
            checked_copies = 1u;
        }
    }
    else if (!root || !fat)
    {
        return false;
    }
    if (sector < CNOR_FAT_SECTOR_MIN || sector > CNOR_FAT_SECTOR_MAX ||
        !cnor_block_shift(sector, &sector_shift) || cluster > CNOR_FAT_CLUSTER_SECTORS_MAX ||
        !cnor_block_shift(cluster, &cluster_shift) ||
        (sector << cluster_shift) > CNOR_FAT_CLUSTER_BYTES_MAX || !reserved || !copies ||
        active >= copies || !fat || !total || (total16 && total32) ||
        ((uint64_t)total << sector_shift) > volume->length)
    {
        return false;
    }
    uint32_t root_bytes = root * CNOR_FAT_ENTRY_BYTES;
    uint32_t root_sectors = (root_bytes + sector - 1u) >> sector_shift;
    uint64_t first_root = (uint64_t)reserved + (uint64_t)copies * fat;
    uint64_t first_data = first_root + root_sectors;
    if (first_data >= total)
    {
        return false;
    }
    uint32_t clusters = (total - (uint32_t)first_data) >> cluster_shift;
    uint64_t fat_bytes = (uint64_t)fat << sector_shift;
    if (wide)
    {
        if (clusters < CNOR_FAT_CLUSTERS_LIMIT || clusters > CNOR_FAT_FAT32_CLUSTERS_MAX ||
            root_cluster < CNOR_FAT_FIRST_CLUSTER || root_cluster > CNOR_FAT_FAT32_LAST_CLUSTER ||
            root_cluster - CNOR_FAT_FIRST_CLUSTER >= clusters ||
            (uint64_t)(clusters + CNOR_FAT_FAT_RESERVED) * CNOR_FAT_FAT32_ENTRY_BYTES > fat_bytes)
        {
            return false;
        }
    }
    else if (clusters < CNOR_FAT_CLUSTERS_MIN || clusters >= CNOR_FAT_CLUSTERS_LIMIT ||
             (clusters + CNOR_FAT_FAT_RESERVED) * CNOR_FAT_FAT_ENTRY_BYTES > fat_bytes)
    {
        return false;
    }
    volume->length = (uint64_t)total << sector_shift;
    volume->geometry.fat = ((uint64_t)reserved + (uint64_t)active * fat) << sector_shift;
    volume->geometry.fat_bytes = fat_bytes;
    volume->geometry.copies = checked_copies;
    volume->geometry.root = first_root << sector_shift;
    volume->geometry.root_entries = root;
    volume->geometry.root_cluster = root_cluster;
    volume->geometry.data = first_data << sector_shift;
    volume->geometry.clusters = clusters;
    volume->geometry.cluster_shift = sector_shift + cluster_shift;
    volume->geometry.cluster_bytes = sector << cluster_shift;
    return true;
}
