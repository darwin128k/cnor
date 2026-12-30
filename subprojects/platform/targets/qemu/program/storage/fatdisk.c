/**
 * @file
 * @brief Losslessly reconstruct sectors of a host-generated FAT test image.
 */
#include "targets/qemu/program/storage/fatdisk.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Logical sector size of the generated disk in bytes.
 */
#ifndef CNOR_QEMU_FATDISK_BLOCK
#    define CNOR_QEMU_FATDISK_BLOCK 512u
#endif
/**
 * @brief Total size of the independently generated disk in logical sectors.
 */
extern const uint32_t cnor_qemu_fat_total_sectors;
/**
 * @brief Sorted logical block addresses for all nonzero sectors.
 */
extern const uint32_t cnor_qemu_fat_lbas[];
/**
 * @brief Exclusive end of the logical block address table.
 */
extern const uint32_t cnor_qemu_fat_lbas_end[];
/**
 * @brief Exact original bytes of the nonzero sectors in table order.
 */
extern const uint8_t cnor_qemu_fat_image[];
/**
 * @brief Exclusive end of the compact sector bytes.
 */
extern const uint8_t cnor_qemu_fat_image_end[];

/**
 * @brief Count generated sparse image entries.
 * @return Number of stored sectors.
 */
static size_t
stored_count(void)
{
    return ((uintptr_t)cnor_qemu_fat_lbas_end - (uintptr_t)cnor_qemu_fat_lbas) / sizeof(uint32_t);
}

/**
 * @brief Recover a complete disk sector from the sparse image.
 * @param[in] lba Valid logical block index.
 * @param[out] data Writable sector.
 */
static void
read_sector(uint32_t lba, uint8_t *data)
{
    size_t count = stored_count();
    size_t lo = 0;
    size_t hi = count;
    while (lo < hi)
    {
        size_t mid = lo + (hi - lo) / 2u;
        if (cnor_qemu_fat_lbas[mid] < lba)
        {
            lo = mid + 1u;
        }
        else
        {
            hi = mid;
        }
    }
    const uint8_t *source = NULL;
    if (lo < count && cnor_qemu_fat_lbas[lo] == lba)
    {
        source = cnor_qemu_fat_image + lo * CNOR_QEMU_FATDISK_BLOCK;
    }
    for (size_t i = 0; i < CNOR_QEMU_FATDISK_BLOCK; ++i)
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
static bool
read_blocks(void *context, uint64_t first, size_t count, uint8_t *data)
{
    (void)context;
    if (first >= cnor_qemu_fat_total_sectors || count > cnor_qemu_fat_total_sectors - first)
    {
        return false;
    }
    for (size_t i = 0; i < count; ++i)
    {
        read_sector((uint32_t)first + (uint32_t)i, data + i * CNOR_QEMU_FATDISK_BLOCK);
    }
    return true;
}

bool
cnor_qemu_fatdisk_init(cnor_block_t *disk)
{
    size_t count = stored_count();
    if (!disk || !count || count > cnor_qemu_fat_total_sectors ||
        count > SIZE_MAX / CNOR_QEMU_FATDISK_BLOCK ||
        (uintptr_t)cnor_qemu_fat_image_end - (uintptr_t)cnor_qemu_fat_image !=
            count * CNOR_QEMU_FATDISK_BLOCK)
    {
        return false;
    }
    for (size_t i = 0; i < count; ++i)
    {
        if (cnor_qemu_fat_lbas[i] >= cnor_qemu_fat_total_sectors ||
            (i && cnor_qemu_fat_lbas[i] <= cnor_qemu_fat_lbas[i - 1u]))
        {
            return false;
        }
    }
    disk->geometry.bytes = CNOR_QEMU_FATDISK_BLOCK;
    disk->geometry.count = cnor_qemu_fat_total_sectors;
    disk->read = read_blocks;
    disk->write = NULL;
    disk->flush = NULL;
    disk->context = NULL;
    return true;
}
