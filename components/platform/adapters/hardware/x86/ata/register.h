/**
 * @file
 * @brief ATA task file registers, commands and identification words.
 */
#ifndef CNOR_X86_ATA_REGISTER_H
#define CNOR_X86_ATA_REGISTER_H

/**
 * @brief First port of the primary channel.
 */
#ifndef CNOR_X86_ATA_PRIMARY_BASE
#    define CNOR_X86_ATA_PRIMARY_BASE 0x1f0u
#endif /* CNOR_X86_ATA_PRIMARY_BASE */
/**
 * @brief Control port of the primary channel.
 */
#ifndef CNOR_X86_ATA_PRIMARY_CONTROL
#    define CNOR_X86_ATA_PRIMARY_CONTROL 0x3f6u
#endif /* CNOR_X86_ATA_PRIMARY_CONTROL */
/**
 * @brief Data register, 16 bits wide.
 */
#ifndef CNOR_X86_ATA_DATA
#    define CNOR_X86_ATA_DATA 0u
#endif /* CNOR_X86_ATA_DATA */
/**
 * @brief Sector count register.
 */
#ifndef CNOR_X86_ATA_COUNT
#    define CNOR_X86_ATA_COUNT 2u
#endif /* CNOR_X86_ATA_COUNT */
/**
 * @brief Bits 0 to 7 of the sector number.
 */
#ifndef CNOR_X86_ATA_LBA_LOW
#    define CNOR_X86_ATA_LBA_LOW 3u
#endif /* CNOR_X86_ATA_LBA_LOW */
/**
 * @brief Bits 8 to 15 of the sector number.
 */
#ifndef CNOR_X86_ATA_LBA_MIDDLE
#    define CNOR_X86_ATA_LBA_MIDDLE 4u
#endif /* CNOR_X86_ATA_LBA_MIDDLE */
/**
 * @brief Bits 16 to 23 of the sector number.
 */
#ifndef CNOR_X86_ATA_LBA_HIGH
#    define CNOR_X86_ATA_LBA_HIGH 5u
#endif /* CNOR_X86_ATA_LBA_HIGH */
/**
 * @brief Device selection and bits 24 to 27 of the sector number.
 */
#ifndef CNOR_X86_ATA_DEVICE
#    define CNOR_X86_ATA_DEVICE 6u
#endif /* CNOR_X86_ATA_DEVICE */
/**
 * @brief Status register when read.
 */
#ifndef CNOR_X86_ATA_STATUS
#    define CNOR_X86_ATA_STATUS 7u
#endif /* CNOR_X86_ATA_STATUS */
/**
 * @brief Command register when written.
 */
#ifndef CNOR_X86_ATA_COMMAND
#    define CNOR_X86_ATA_COMMAND 7u
#endif /* CNOR_X86_ATA_COMMAND */
/**
 * @brief Control value that keeps the interrupt line quiet.
 */
#ifndef CNOR_X86_ATA_CONTROL_POLLED
#    define CNOR_X86_ATA_CONTROL_POLLED 0x02u
#endif /* CNOR_X86_ATA_CONTROL_POLLED */
/**
 * @brief First device of the channel with linear sector numbers.
 */
#ifndef CNOR_X86_ATA_DEVICE_FIRST
#    define CNOR_X86_ATA_DEVICE_FIRST 0xe0u
#endif /* CNOR_X86_ATA_DEVICE_FIRST */
/**
 * @brief Sector number bits in the device register.
 */
#ifndef CNOR_X86_ATA_DEVICE_LBA_MASK
#    define CNOR_X86_ATA_DEVICE_LBA_MASK 0x0fu
#endif /* CNOR_X86_ATA_DEVICE_LBA_MASK */
/**
 * @brief Distance between two sector number registers in bits.
 */
#ifndef CNOR_X86_ATA_LBA_BYTE_SHIFT
#    define CNOR_X86_ATA_LBA_BYTE_SHIFT 8u
#endif /* CNOR_X86_ATA_LBA_BYTE_SHIFT */
/**
 * @brief The last command failed.
 */
#ifndef CNOR_X86_ATA_STATUS_ERROR
#    define CNOR_X86_ATA_STATUS_ERROR 0x01u
#endif /* CNOR_X86_ATA_STATUS_ERROR */
/**
 * @brief The device waits for a data transfer.
 */
#ifndef CNOR_X86_ATA_STATUS_REQUEST
#    define CNOR_X86_ATA_STATUS_REQUEST 0x08u
#endif /* CNOR_X86_ATA_STATUS_REQUEST */
/**
 * @brief The device has a fault.
 */
#ifndef CNOR_X86_ATA_STATUS_FAULT
#    define CNOR_X86_ATA_STATUS_FAULT 0x20u
#endif /* CNOR_X86_ATA_STATUS_FAULT */
/**
 * @brief The device is busy, all other bits are invalid.
 */
#ifndef CNOR_X86_ATA_STATUS_BUSY
#    define CNOR_X86_ATA_STATUS_BUSY 0x80u
#endif /* CNOR_X86_ATA_STATUS_BUSY */
/**
 * @brief Value of a channel without any device.
 */
#ifndef CNOR_X86_ATA_STATUS_ABSENT
#    define CNOR_X86_ATA_STATUS_ABSENT 0xffu
#endif /* CNOR_X86_ATA_STATUS_ABSENT */
/**
 * @brief Command: describe the device.
 */
#ifndef CNOR_X86_ATA_IDENTIFY
#    define CNOR_X86_ATA_IDENTIFY 0xecu
#endif /* CNOR_X86_ATA_IDENTIFY */
/**
 * @brief Command: read sectors.
 */
#ifndef CNOR_X86_ATA_READ
#    define CNOR_X86_ATA_READ 0x20u
#endif /* CNOR_X86_ATA_READ */
/**
 * @brief Command: write sectors.
 */
#ifndef CNOR_X86_ATA_WRITE
#    define CNOR_X86_ATA_WRITE 0x30u
#endif /* CNOR_X86_ATA_WRITE */
/**
 * @brief Command: store the write cache.
 */
#ifndef CNOR_X86_ATA_FLUSH
#    define CNOR_X86_ATA_FLUSH 0xe7u
#endif /* CNOR_X86_ATA_FLUSH */
/**
 * @brief Status reads that take the 400 nanoseconds of a selection.
 */
#ifndef CNOR_X86_ATA_SETTLE_READS
#    define CNOR_X86_ATA_SETTLE_READS 15u
#endif /* CNOR_X86_ATA_SETTLE_READS */
/**
 * @brief Bound of one wait in status reads, about 30 seconds on a real bus.
 */
#ifndef CNOR_X86_ATA_POLL_LIMIT
#    define CNOR_X86_ATA_POLL_LIMIT 30000000u
#endif /* CNOR_X86_ATA_POLL_LIMIT */
/**
 * @brief Data words of one sector.
 */
#ifndef CNOR_X86_ATA_SECTOR_WORDS
#    define CNOR_X86_ATA_SECTOR_WORDS 256u
#endif /* CNOR_X86_ATA_SECTOR_WORDS */
/**
 * @brief Bytes of one sector.
 */
#ifndef CNOR_X86_ATA_SECTOR_BYTES
#    define CNOR_X86_ATA_SECTOR_BYTES 512u
#endif /* CNOR_X86_ATA_SECTOR_BYTES */
/**
 * @brief Identification word with the addressing capability.
 */
#ifndef CNOR_X86_ATA_IDENTIFY_CAPABILITIES
#    define CNOR_X86_ATA_IDENTIFY_CAPABILITIES 49u
#endif /* CNOR_X86_ATA_IDENTIFY_CAPABILITIES */
/**
 * @brief Capability bit of linear sector numbers.
 */
#ifndef CNOR_X86_ATA_IDENTIFY_LBA
#    define CNOR_X86_ATA_IDENTIFY_LBA 0x0200u
#endif /* CNOR_X86_ATA_IDENTIFY_LBA */
/**
 * @brief Identification word with the lower half of the sector count.
 */
#ifndef CNOR_X86_ATA_IDENTIFY_SECTORS_LOW
#    define CNOR_X86_ATA_IDENTIFY_SECTORS_LOW 60u
#endif /* CNOR_X86_ATA_IDENTIFY_SECTORS_LOW */
/**
 * @brief Identification word with the upper half of the sector count.
 */
#ifndef CNOR_X86_ATA_IDENTIFY_SECTORS_HIGH
#    define CNOR_X86_ATA_IDENTIFY_SECTORS_HIGH 61u
#endif /* CNOR_X86_ATA_IDENTIFY_SECTORS_HIGH */
/**
 * @brief Identification word about the sector size.
 */
#ifndef CNOR_X86_ATA_IDENTIFY_SECTOR
#    define CNOR_X86_ATA_IDENTIFY_SECTOR 106u
#endif /* CNOR_X86_ATA_IDENTIFY_SECTOR */
/**
 * @brief Bits that tell whether sectors are larger than 512 bytes.
 */
#ifndef CNOR_X86_ATA_IDENTIFY_SECTOR_MASK
#    define CNOR_X86_ATA_IDENTIFY_SECTOR_MASK 0xd000u
#endif /* CNOR_X86_ATA_IDENTIFY_SECTOR_MASK */
/**
 * @brief Value of these bits for larger sectors.
 */
#ifndef CNOR_X86_ATA_IDENTIFY_SECTOR_LARGE
#    define CNOR_X86_ATA_IDENTIFY_SECTOR_LARGE 0x5000u
#endif /* CNOR_X86_ATA_IDENTIFY_SECTOR_LARGE */
/**
 * @brief Width of one identification word in bits.
 */
#ifndef CNOR_X86_ATA_WORD_SHIFT
#    define CNOR_X86_ATA_WORD_SHIFT 16u
#endif /* CNOR_X86_ATA_WORD_SHIFT */
/**
 * @brief Largest number of sectors that 28 bits address.
 */
#ifndef CNOR_X86_ATA_SECTORS_MAX
#    define CNOR_X86_ATA_SECTORS_MAX 0x0fffffffu
#endif /* CNOR_X86_ATA_SECTORS_MAX */

#endif /* CNOR_X86_ATA_REGISTER_H */
