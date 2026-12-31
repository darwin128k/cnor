/**
 * @file
 * @brief Polled single-sector ATA transfers.
 */
#include "adapters/hardware/x86/ata/ata.h"
#include "adapters/hardware/x86/ata/register.h"
#include "adapters/hardware/x86/port.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Wait until the device is no longer busy.
 * @param[in] disk Disk with a selected device.
 * @param[in] request Whether the device has to ask for a data transfer.
 * @return true for an idle device without an error, or for the requested transfer.
 */
static lh_bool_t
wait(const cnor_x86_ata_t *disk, lh_bool_t request)
{
    for (lh_u32_t i = 0; i < CNOR_X86_ATA_POLL_LIMIT; ++i)
    {
        lh_u8_t status = cnor_x86_port_read8((lh_u16_t)(disk->base + CNOR_X86_ATA_STATUS));
        if (status & CNOR_X86_ATA_STATUS_BUSY)
        {
            continue;
        }
        if (status & (CNOR_X86_ATA_STATUS_ERROR | CNOR_X86_ATA_STATUS_FAULT))
        {
            return lh_bool_false;
        }
        if (!request || (status & CNOR_X86_ATA_STATUS_REQUEST))
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Give a device time to show a valid status.
 * @param[in] disk Disk with its ports set.
 */
static void
settle(const cnor_x86_ata_t *disk)
{
    for (lh_u32_t i = 0; i < CNOR_X86_ATA_SETTLE_READS; ++i)
    {
        (void)cnor_x86_port_read8(disk->control);
    }
}

/**
 * @brief Write one register of the channel.
 * @param[in] disk Disk with its ports set.
 * @param[in] offset Register offset.
 * @param[in] value Register value.
 */
static void
put(const cnor_x86_ata_t *disk, lh_u32_t offset, lh_u32_t value)
{
    cnor_x86_port_write8((lh_u16_t)(disk->base + offset), (lh_u8_t)value);
}

/**
 * @brief Start a command on the first device.
 * @param[in] disk Disk with its ports set.
 * @param[in] command Command number.
 * @param[in] sector First sector below the 28-bit limit.
 * @param[in] count Sector count, zero for a command without sectors.
 * @return true if the device was idle and has got the command.
 */
static lh_bool_t
issue(const cnor_x86_ata_t *disk, lh_u8_t command, lh_u32_t sector, lh_u8_t count)
{
    /* An error of the previous command is still visible, so only wait for the device. */
    lh_u32_t polls = CNOR_X86_ATA_POLL_LIMIT;
    while (cnor_x86_port_read8((lh_u16_t)(disk->base + CNOR_X86_ATA_STATUS)) &
           (CNOR_X86_ATA_STATUS_BUSY | CNOR_X86_ATA_STATUS_REQUEST))
    {
        if (!--polls)
        {
            return lh_bool_false;
        }
    }
    put(disk, CNOR_X86_ATA_DEVICE,
        CNOR_X86_ATA_DEVICE_FIRST |
            ((sector >> (CNOR_X86_ATA_LBA_BYTE_SHIFT * 3u)) & CNOR_X86_ATA_DEVICE_LBA_MASK));
    settle(disk);
    put(disk, CNOR_X86_ATA_COUNT, count);
    put(disk, CNOR_X86_ATA_LBA_LOW, sector);
    put(disk, CNOR_X86_ATA_LBA_MIDDLE, sector >> CNOR_X86_ATA_LBA_BYTE_SHIFT);
    put(disk, CNOR_X86_ATA_LBA_HIGH, sector >> (CNOR_X86_ATA_LBA_BYTE_SHIFT * 2u));
    put(disk, CNOR_X86_ATA_COMMAND, command);
    settle(disk);
    return lh_bool_true;
}

/**
 * @brief Read sectors one by one.
 * @param[in,out] context Initialized disk.
 * @param[in] first First sector within the capacity.
 * @param[in] count Number of sectors.
 * @param[out] data Writable output.
 * @return true after all sectors.
 */
static lh_bool_t
read_blocks(void *context, lh_u64_t first, lh_usize_t count, lh_u8_t *data)
{
    const cnor_x86_ata_t *disk = context;
    for (lh_usize_t i = 0; i < count; ++i)
    {
        if (!issue(disk, CNOR_X86_ATA_READ, (lh_u32_t)(first + i), 1u) || !wait(disk, lh_bool_true))
        {
            return lh_bool_false;
        }
        for (lh_u32_t j = 0; j < CNOR_X86_ATA_SECTOR_WORDS; ++j)
        {
            lh_bit_pack_le16(cnor_x86_port_read16((lh_u16_t)(disk->base + CNOR_X86_ATA_DATA)),
                             data);
            data += sizeof(lh_u16_t);
        }
    }
    return lh_bool_true;
}

/**
 * @brief Write sectors one by one.
 * @param[in,out] context Initialized disk.
 * @param[in] first First sector within the capacity.
 * @param[in] count Number of sectors.
 * @param[in] data Readable source.
 * @return true once the disk has accepted all sectors.
 */
static lh_bool_t
write_blocks(void *context, lh_u64_t first, lh_usize_t count, const lh_u8_t *data)
{
    const cnor_x86_ata_t *disk = context;
    for (lh_usize_t i = 0; i < count; ++i)
    {
        if (!issue(disk, CNOR_X86_ATA_WRITE, (lh_u32_t)(first + i), 1u) ||
            !wait(disk, lh_bool_true))
        {
            return lh_bool_false;
        }
        for (lh_u32_t j = 0; j < CNOR_X86_ATA_SECTOR_WORDS; ++j)
        {
            cnor_x86_port_write16((lh_u16_t)(disk->base + CNOR_X86_ATA_DATA),
                                  lh_bit_unpack_le16(data));
            data += sizeof(lh_u16_t);
        }
        settle(disk);
        if (!wait(disk, lh_bool_false))
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

/**
 * @brief Store the write cache of the disk.
 * @param[in,out] context Initialized disk.
 * @return true once every written sector is stored.
 */
static lh_bool_t
flush(void *context)
{
    const cnor_x86_ata_t *disk = context;
    return issue(disk, CNOR_X86_ATA_FLUSH, 0u, 0u) && wait(disk, lh_bool_false);
}

lh_bool_t
cnor_x86_ata_init(cnor_x86_ata_t *disk)
{
    lh_u32_t sectors = 0;
    lh_bool_t linear = lh_bool_false;
    lh_bool_t large = lh_bool_false;
    if (!disk)
    {
        return lh_bool_false;
    }
    cnor_x86_port_write8(disk->control, CNOR_X86_ATA_CONTROL_POLLED);
    put(disk, CNOR_X86_ATA_DEVICE, CNOR_X86_ATA_DEVICE_FIRST);
    settle(disk);
    if (cnor_x86_port_read8((lh_u16_t)(disk->base + CNOR_X86_ATA_STATUS)) ==
            CNOR_X86_ATA_STATUS_ABSENT ||
        !issue(disk, CNOR_X86_ATA_IDENTIFY, 0u, 0u) ||
        !cnor_x86_port_read8((lh_u16_t)(disk->base + CNOR_X86_ATA_STATUS)) ||
        !wait(disk, lh_bool_true))
    {
        /* Nobody is there, or a device of another kind has refused the command. */
        return lh_bool_false;
    }
    for (lh_u32_t i = 0; i < CNOR_X86_ATA_SECTOR_WORDS; ++i)
    {
        lh_u32_t word = cnor_x86_port_read16((lh_u16_t)(disk->base + CNOR_X86_ATA_DATA));
        switch (i)
        {
        case CNOR_X86_ATA_IDENTIFY_CAPABILITIES:
            linear = (word & CNOR_X86_ATA_IDENTIFY_LBA) != 0;
            break;
        case CNOR_X86_ATA_IDENTIFY_SECTORS_LOW:
            sectors |= word;
            break;
        case CNOR_X86_ATA_IDENTIFY_SECTORS_HIGH:
            sectors |= word << CNOR_X86_ATA_WORD_SHIFT;
            break;
        case CNOR_X86_ATA_IDENTIFY_SECTOR:
            large =
                (word & CNOR_X86_ATA_IDENTIFY_SECTOR_MASK) == CNOR_X86_ATA_IDENTIFY_SECTOR_LARGE;
            break;
        default:
            break;
        }
    }
    if (!linear || large || !sectors || sectors > CNOR_X86_ATA_SECTORS_MAX)
    {
        return lh_bool_false;
    }
    disk->block.geometry.bytes = CNOR_X86_ATA_SECTOR_BYTES;
    disk->block.geometry.count = sectors;
    disk->block.read = read_blocks;
    disk->block.write = write_blocks;
    disk->block.flush = flush;
    disk->block.context = disk;
    return lh_bool_true;
}
