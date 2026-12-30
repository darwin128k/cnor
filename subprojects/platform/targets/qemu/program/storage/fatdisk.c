/**
 * @file
 * @brief Losslessly reconstruct sectors of a host-generated FAT test image.
 */
#include "targets/qemu/program/storage/fatdisk.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Logical sector size of the generated disk in bytes.
 */
#ifndef CNOR_QEMU_FATDISK_BLOCK
#    define CNOR_QEMU_FATDISK_BLOCK 512u

#endif /* CNOR_QEMU_FATDISK_BLOCK */
/**
 * @brief Total size of the independently generated disk in logical sectors.
 */
extern const cnor_uint32_t cnor_qemu_fat_total_sectors;
/**
 * @brief Sorted logical block addresses for all nonzero sectors.
 */
extern const cnor_uint32_t cnor_qemu_fat_lbas[];
/**
 * @brief Exclusive end of the logical block address table.
 */
extern const cnor_uint32_t cnor_qemu_fat_lbas_end[];
/**
 * @brief Exact original bytes of the nonzero sectors in table order.
 */
extern const cnor_uint8_t cnor_qemu_fat_image[];
/**
 * @brief Exclusive end of the compact sector bytes.
 */
extern const cnor_uint8_t cnor_qemu_fat_image_end[];

/**
 * @brief Count generated sparse image entries.
 * @return Number of stored sectors.
 */
static cnor_size_t
stored_count(void)
{
    return ((cnor_uintptr_t)cnor_qemu_fat_lbas_end - (cnor_uintptr_t)cnor_qemu_fat_lbas) /
           sizeof(cnor_uint32_t);
}

/**
 * @brief Recover a complete disk sector from the sparse image.
 * @param[in] lba Valid logical block index.
 * @param[out] data Writable sector.
 */
static void
read_sector(cnor_uint32_t lba, cnor_uint8_t *data)
{
    cnor_size_t count = stored_count();
    cnor_size_t lo = 0;
    cnor_size_t hi = count;
    while (lo < hi)
    {
        cnor_size_t mid = lo + (hi - lo) / 2u;
        if (cnor_qemu_fat_lbas[mid] < lba)
        {
            lo = mid + 1u;
        }
        else
        {
            hi = mid;
        }
    }
    const cnor_uint8_t *source = CNOR_NULL;
    if (lo < count && cnor_qemu_fat_lbas[lo] == lba)
    {
        source = cnor_qemu_fat_image + lo * CNOR_QEMU_FATDISK_BLOCK;
    }
    for (cnor_size_t i = 0; i < CNOR_QEMU_FATDISK_BLOCK; ++i)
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
static cnor_bool_t
read_blocks(void *context, cnor_uint64_t first, cnor_size_t count, cnor_uint8_t *data)
{
    (void)context;
    if (first >= cnor_qemu_fat_total_sectors || count > cnor_qemu_fat_total_sectors - first)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        read_sector((cnor_uint32_t)first + (cnor_uint32_t)i, data + i * CNOR_QEMU_FATDISK_BLOCK);
    }
    return CNOR_TRUE;
}

cnor_bool_t
cnor_qemu_fatdisk_init(cnor_block_t *disk)
{
    cnor_size_t count = stored_count();
    if (!disk || !count || count > cnor_qemu_fat_total_sectors ||
        count > CNOR_SIZE_MAX / CNOR_QEMU_FATDISK_BLOCK ||
        (cnor_uintptr_t)cnor_qemu_fat_image_end - (cnor_uintptr_t)cnor_qemu_fat_image !=
            count * CNOR_QEMU_FATDISK_BLOCK)
    {
        return CNOR_FALSE;
    }
    for (cnor_size_t i = 0; i < count; ++i)
    {
        if (cnor_qemu_fat_lbas[i] >= cnor_qemu_fat_total_sectors ||
            (i && cnor_qemu_fat_lbas[i] <= cnor_qemu_fat_lbas[i - 1u]))
        {
            return CNOR_FALSE;
        }
    }
    disk->geometry.bytes = CNOR_QEMU_FATDISK_BLOCK;
    disk->geometry.count = cnor_qemu_fat_total_sectors;
    disk->read = read_blocks;
    disk->write = CNOR_NULL;
    disk->flush = CNOR_NULL;
    disk->context = CNOR_NULL;
    return CNOR_TRUE;
}
