/**
 * @file
 * @brief Validated volume geometry and bounded byte access.
 */
#include "cnor/fs/fat/layout.h"
#include "cnor/fs/fat/format.h"
#include "cnor/fs/block/bytes.h"
#include "lh/core/bit/endian.h"
#include "lh/core/util/interval.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

lh_u16_t
cnor_fs_fat_word(const lh_u8_t *data)
{
    return lh_bit_unpack_le16(data);
}

lh_u32_t
cnor_fs_fat_dword(const lh_u8_t *data)
{
    return lh_bit_unpack_le32(data);
}

lh_bool_t
cnor_fs_fat_read_bytes(const cnor_fs_fat_t *volume, lh_u64_t offset, lh_u8_t *data, lh_usize_t size)
{
    return lh_interval_ropen_contains_range_by_size(0u, volume->length, offset, size) &&
           cnor_fs_block_bytes_read(volume->block, volume->base + offset, data, size,
                                    volume->scratch, volume->scratch_size);
}

lh_bool_t
cnor_fs_fat_write_bytes(const cnor_fs_fat_t *volume, lh_u64_t offset, const lh_u8_t *data,
                        lh_usize_t size)
{
    return lh_interval_ropen_contains_range_by_size(0u, volume->length, offset, size) &&
           cnor_fs_block_bytes_write(volume->block, volume->base + offset, data, size,
                                     volume->scratch, volume->scratch_size);
}

lh_bool_t
cnor_fs_fat_zero_bytes(const cnor_fs_fat_t *volume, lh_u64_t offset, lh_u32_t size)
{
    return lh_interval_ropen_contains_range_by_size(0u, volume->length, offset, size) &&
           cnor_fs_block_bytes_zero(volume->block, volume->base + offset, size, volume->scratch,
                                    volume->scratch_size);
}

/**
 * @brief Locate the free-cluster count of a FAT32 volume.
 * @param[in] volume Volume with a checked extent.
 * @param[in] sector Number of the information sector from the boot record.
 * @param[in] reserved Number of reserved sectors.
 * @param[in] sector_shift Base-two logarithm of the sector size.
 * @return Volume offset of the count, zero if there is no valid information sector.
 */
static lh_u64_t
free_count(const cnor_fs_fat_t *volume, lh_u32_t sector, lh_u32_t reserved, lh_u32_t sector_shift)
{
    lh_u8_t bytes[sizeof(lh_u32_t)];
    lh_u64_t offset = (lh_u64_t)sector << sector_shift;
    if (!sector || sector >= reserved ||
        !cnor_fs_fat_read_bytes(volume, offset, bytes, sizeof(bytes)) ||
        cnor_fs_fat_dword(bytes) != CNOR_FS_FAT_INFORMATION_LEAD ||
        !cnor_fs_fat_read_bytes(volume, offset + CNOR_FS_FAT_INFORMATION_STRUCT_OFFSET, bytes,
                                sizeof(bytes)) ||
        cnor_fs_fat_dword(bytes) != CNOR_FS_FAT_INFORMATION_STRUCT)
    {
        return 0;
    }
    return offset + CNOR_FS_FAT_INFORMATION_FREE_OFFSET;
}

lh_bool_t
cnor_fs_fat_geometry(cnor_fs_fat_t *volume)
{
    lh_u8_t boot[CNOR_FS_FAT_BOOT_BYTES];
    if (!cnor_fs_fat_read_bytes(volume, 0, boot, sizeof(boot)) ||
        cnor_fs_fat_word(boot + CNOR_FS_FAT_SIGNATURE_OFFSET) != CNOR_FS_FAT_SIGNATURE)
    {
        return lh_bool_false;
    }
    lh_u32_t sector = cnor_fs_fat_word(boot + CNOR_FS_FAT_SECTOR_OFFSET);
    lh_u32_t cluster = boot[CNOR_FS_FAT_CLUSTER_OFFSET];
    lh_u32_t reserved = cnor_fs_fat_word(boot + CNOR_FS_FAT_RESERVED_OFFSET);
    lh_u32_t copies = boot[CNOR_FS_FAT_COPIES_OFFSET];
    lh_u32_t root = cnor_fs_fat_word(boot + CNOR_FS_FAT_ROOT_OFFSET);
    lh_u32_t fat16 = cnor_fs_fat_word(boot + CNOR_FS_FAT_FAT_OFFSET);
    lh_u32_t total16 = cnor_fs_fat_word(boot + CNOR_FS_FAT_TOTAL16_OFFSET);
    lh_u32_t total32 = cnor_fs_fat_dword(boot + CNOR_FS_FAT_TOTAL32_OFFSET);
    lh_u32_t total = total16 ? total16 : total32;
    lh_u32_t sector_shift;
    lh_u32_t cluster_shift;
    lh_bool_t wide = volume->kind == CNOR_FS_FAT_KIND_32;
    lh_u32_t fat = fat16;
    lh_u32_t root_cluster = 0;
    lh_u32_t active = 0;
    lh_u32_t checked_copies = copies;
    if (wide)
    {
        fat = cnor_fs_fat_dword(boot + CNOR_FS_FAT_FAT32_OFFSET);
        root_cluster = cnor_fs_fat_dword(boot + CNOR_FS_FAT_ROOT_CLUSTER_OFFSET);
        lh_u16_t flags = cnor_fs_fat_word(boot + CNOR_FS_FAT_FLAGS_OFFSET);
        if (fat16 || root || total16 || cnor_fs_fat_word(boot + CNOR_FS_FAT_VERSION_OFFSET) ||
            (flags & CNOR_FS_FAT_FAT32_FLAGS_RESERVED))
        {
            return lh_bool_false;
        }
        if (flags & CNOR_FS_FAT_FAT32_SINGLE)
        {
            active = flags & CNOR_FS_FAT_FAT32_ACTIVE;
            checked_copies = 1u;
        }
    }
    else if (!root || !fat)
    {
        return lh_bool_false;
    }
    if (sector < CNOR_FS_FAT_SECTOR_MIN || sector > CNOR_FS_FAT_SECTOR_MAX ||
        !cnor_fs_block_shift(sector, &sector_shift) || cluster > CNOR_FS_FAT_CLUSTER_SECTORS_MAX ||
        !cnor_fs_block_shift(cluster, &cluster_shift) ||
        (sector << cluster_shift) > CNOR_FS_FAT_CLUSTER_BYTES_MAX || !reserved || !copies ||
        active >= copies || !fat || !total || (total16 && total32) ||
        ((lh_u64_t)total << sector_shift) > volume->length)
    {
        return lh_bool_false;
    }
    lh_u32_t root_bytes = root * CNOR_FS_FAT_ENTRY_BYTES;
    lh_u32_t root_sectors = (root_bytes + sector - 1u) >> sector_shift;
    lh_u64_t first_root = (lh_u64_t)reserved + (lh_u64_t)copies * fat;
    lh_u64_t first_data = first_root + root_sectors;
    if (first_data >= total)
    {
        return lh_bool_false;
    }
    lh_u32_t clusters = (total - (lh_u32_t)first_data) >> cluster_shift;
    lh_u64_t fat_bytes = (lh_u64_t)fat << sector_shift;
    if (wide)
    {
        if (clusters < CNOR_FS_FAT_CLUSTERS_LIMIT || clusters > CNOR_FS_FAT_FAT32_CLUSTERS_MAX ||
            root_cluster < CNOR_FS_FAT_FIRST_CLUSTER ||
            root_cluster > CNOR_FS_FAT_FAT32_LAST_CLUSTER ||
            root_cluster - CNOR_FS_FAT_FIRST_CLUSTER >= clusters ||
            (lh_u64_t)(clusters + CNOR_FS_FAT_FAT_RESERVED) * CNOR_FS_FAT_FAT32_ENTRY_BYTES >
                fat_bytes)
        {
            return lh_bool_false;
        }
    }
    else if (clusters < CNOR_FS_FAT_CLUSTERS_MIN || clusters >= CNOR_FS_FAT_CLUSTERS_LIMIT ||
             (clusters + CNOR_FS_FAT_FAT_RESERVED) * CNOR_FS_FAT_FAT_ENTRY_BYTES > fat_bytes)
    {
        return lh_bool_false;
    }
    volume->length = (lh_u64_t)total << sector_shift;
    volume->geometry.fat = ((lh_u64_t)reserved + (lh_u64_t)active * fat) << sector_shift;
    volume->geometry.fat_bytes = fat_bytes;
    volume->geometry.copies = checked_copies;
    volume->geometry.root = first_root << sector_shift;
    volume->geometry.root_entries = root;
    volume->geometry.root_cluster = root_cluster;
    volume->geometry.data = first_data << sector_shift;
    volume->geometry.clusters = clusters;
    volume->geometry.cluster_shift = sector_shift + cluster_shift;
    volume->geometry.cluster_bytes = sector << cluster_shift;
    volume->geometry.free_count =
        wide ? free_count(volume, cnor_fs_fat_word(boot + CNOR_FS_FAT_INFORMATION_OFFSET), reserved,
                          sector_shift)
             : 0u;
    return lh_bool_true;
}
