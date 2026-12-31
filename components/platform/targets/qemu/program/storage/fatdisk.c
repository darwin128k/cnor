/**
 * @file
 * @brief Losslessly reconstruct sectors of a host-generated FAT test image.
 */
#include "targets/qemu/program/storage/fatdisk.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Logical sector size of the generated disk in bytes.
 */
#ifndef CNOR_QEMU_FATDISK_BLOCK
#    define CNOR_QEMU_FATDISK_BLOCK 512u
#endif /* CNOR_QEMU_FATDISK_BLOCK */
/**
 * @brief Total size of the independently generated disk in logical sectors.
 */
extern const lh_u32_t cnor_qemu_fat_total_sectors;
/**
 * @brief Sorted logical block addresses for all nonzero sectors.
 */
extern const lh_u32_t cnor_qemu_fat_lbas[];
/**
 * @brief Exclusive end of the logical block address table.
 */
extern const lh_u32_t cnor_qemu_fat_lbas_end[];
/**
 * @brief Exact original bytes of the nonzero sectors in table order.
 */
extern const lh_u8_t cnor_qemu_fat_image[];
/**
 * @brief Exclusive end of the compact sector bytes.
 */
extern const lh_u8_t cnor_qemu_fat_image_end[];

/**
 * @brief Count generated sparse image entries.
 * @return Number of stored sectors.
 */
static lh_usize_t
stored_count(void)
{
    return ((lh_uaddr_t)cnor_qemu_fat_lbas_end - (lh_uaddr_t)cnor_qemu_fat_lbas) / sizeof(lh_u32_t);
}

/**
 * @brief Recover a complete disk sector from the sparse image.
 * @param[in] lba Valid logical block index.
 * @param[out] data Writable sector.
 */
static void
read_sector(lh_u32_t lba, lh_u8_t *data)
{
    lh_usize_t count = stored_count();
    lh_usize_t lo = 0;
    lh_usize_t hi = count;
    while (lo < hi)
    {
        lh_usize_t mid = lo + (hi - lo) / 2u;
        if (cnor_qemu_fat_lbas[mid] < lba)
        {
            lo = mid + 1u;
        }
        else
        {
            hi = mid;
        }
    }
    const lh_u8_t *source = lh_null;
    if (lo < count && cnor_qemu_fat_lbas[lo] == lba)
    {
        source = cnor_qemu_fat_image + lo * CNOR_QEMU_FATDISK_BLOCK;
    }
    for (lh_usize_t i = 0; i < CNOR_QEMU_FATDISK_BLOCK; ++i)
    {
        data[i] = source ? source[i] : 0;
    }
}

/**
 * @brief Read original disk sectors with zero-sector expansion.
 * @param[in,out] context Unused; the linked image is immutable.
 * @param[in] first Requested first logical block.
 * @param[in] count Number of complete blocks.
 * @param[out] data Writable buffer for the validated range.
 * @return true on complete transfer.
 */
static lh_bool_t
read_blocks(void *context, lh_u64_t first, lh_usize_t count, lh_u8_t *data)
{
    (void)context;
    if (first >= cnor_qemu_fat_total_sectors || count > cnor_qemu_fat_total_sectors - first)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        read_sector((lh_u32_t)first + (lh_u32_t)i, data + i * CNOR_QEMU_FATDISK_BLOCK);
    }
    return lh_bool_true;
}

lh_bool_t
cnor_qemu_fatdisk_init(cnor_fs_block_t *disk)
{
    lh_usize_t count = stored_count();
    if (!disk || !count || count > cnor_qemu_fat_total_sectors ||
        count > LH_USIZE_T_MAX / CNOR_QEMU_FATDISK_BLOCK ||
        (lh_uaddr_t)cnor_qemu_fat_image_end - (lh_uaddr_t)cnor_qemu_fat_image !=
            count * CNOR_QEMU_FATDISK_BLOCK)
    {
        return lh_bool_false;
    }
    for (lh_usize_t i = 0; i < count; ++i)
    {
        if (cnor_qemu_fat_lbas[i] >= cnor_qemu_fat_total_sectors ||
            (i && cnor_qemu_fat_lbas[i] <= cnor_qemu_fat_lbas[i - 1u]))
        {
            return lh_bool_false;
        }
    }
    disk->geometry.bytes = CNOR_QEMU_FATDISK_BLOCK;
    disk->geometry.count = cnor_qemu_fat_total_sectors;
    disk->read = read_blocks;
    disk->write = lh_null;
    disk->flush = lh_null;
    disk->context = lh_null;
    return lh_bool_true;
}
