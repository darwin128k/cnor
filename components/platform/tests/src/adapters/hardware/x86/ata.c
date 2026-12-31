/**
 * @file
 * @brief Verify the polled ATA disk on simulated ports.
 */
#include "adapters/hardware/x86/ata/ata.h"
#include "adapters/hardware/x86/port.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Report a failed assertion.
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
 * @brief Number of simulated sectors.
 */
#ifndef SECTORS
#    define SECTORS 16u
#endif /* SECTORS */
/**
 * @brief First port of the simulated channel.
 */
#ifndef BASE
#    define BASE 0x1f0u
#endif /* BASE */
/**
 * @brief Control port of the simulated channel.
 */
#ifndef CONTROL
#    define CONTROL 0x3f6u
#endif /* CONTROL */

/**
 * @brief Simulated channel with one device.
 */
static struct
{
    /**
     * @brief Sector contents behind the cache.
     */
    uint16_t stored[SECTORS][256];
    /**
     * @brief Sector contents as the disk reports them.
     */
    uint16_t cached[SECTORS][256];
    /**
     * @brief Identification answer.
     */
    uint16_t identity[256];
    /**
     * @brief Written task file registers.
     */
    uint8_t registers[8];
    /**
     * @brief Current status, without the busy bit.
     */
    uint8_t status;
    /**
     * @brief Remaining busy status reads.
     */
    unsigned busy;
    /**
     * @brief Busy status reads after a command.
     */
    unsigned delay;
    /**
     * @brief Current data buffer, or NULL.
     */
    uint16_t *buffer;
    /**
     * @brief Transferred words.
     */
    unsigned position;
    /**
     * @brief Whether the buffer takes data.
     */
    bool writing;
    /**
     * @brief Command that ends in an error, zero for none.
     */
    uint8_t failing;
    /**
     * @brief Whether interrupts are off.
     */
    bool quiet;
    /**
     * @brief Accesses that a real device would not permit.
     */
    unsigned violations;
} channel;

lh_u8_t
cnor_x86_port_read8(lh_u16_t port)
{
    if (port == CONTROL)
    {
        return 0x80u;
    }
    if (port != BASE + 7u)
    {
        ++channel.violations;
        return 0xffu;
    }
    if (channel.busy)
    {
        --channel.busy;
        /* The other bits mean nothing while the device is busy. */
        return 0x80u | 0x01u | 0x08u;
    }
    return channel.status;
}

void
cnor_x86_port_write8(lh_u16_t port, lh_u8_t value)
{
    if (port == CONTROL)
    {
        channel.quiet = value == 2u;
        return;
    }
    if (port < BASE || port > BASE + 7u || channel.busy || channel.buffer)
    {
        ++channel.violations;
        return;
    }
    channel.registers[port - BASE] = value;
    if (port != BASE + 7u || channel.status == 0xffu || !channel.status)
    {
        return;
    }
    uint32_t sector = channel.registers[3] | (uint32_t)channel.registers[4] << 8u |
                      (uint32_t)channel.registers[5] << 16u |
                      (uint32_t)(channel.registers[6] & 0x0fu) << 24u;
    channel.busy = channel.delay;
    channel.position = 0;
    channel.status = 0x40u;
    if (value == channel.failing || channel.registers[6] >> 4u != 0xeu)
    {
        channel.status = 0x41u;
        return;
    }
    switch (value)
    {
    case 0xecu:
        channel.buffer = channel.identity;
        channel.writing = false;
        break;
    case 0x20u:
    case 0x30u:
        if (sector >= SECTORS || channel.registers[2] != 1u)
        {
            channel.status = 0x41u;
            return;
        }
        channel.buffer = channel.cached[sector];
        channel.writing = value == 0x30u;
        break;
    case 0xe7u:
        memcpy(channel.stored, channel.cached, sizeof(channel.stored));
        return;
    default:
        ++channel.violations;
        return;
    }
    channel.status = 0x48u;
}

/**
 * @brief Count one transferred word and end the transfer after the last one.
 * @param[in] writing Direction of the access.
 * @return Index of the word.
 */
static unsigned
advance(bool writing)
{
    if (channel.busy || !channel.buffer || channel.writing != writing)
    {
        ++channel.violations;
        return 0;
    }
    return channel.position++;
}

/**
 * @brief Leave the data phase when it is complete.
 */
static void
complete(void)
{
    if (channel.position == 256u)
    {
        channel.buffer = NULL;
        channel.status = 0x40u;
        channel.busy = channel.writing ? channel.delay : 0u;
    }
}

lh_u16_t
cnor_x86_port_read16(lh_u16_t port)
{
    unsigned index = advance(false);
    uint16_t value = channel.buffer && port == BASE ? channel.buffer[index] : 0u;
    complete();
    return value;
}

void
cnor_x86_port_write16(lh_u16_t port, lh_u16_t value)
{
    unsigned index = advance(true);
    if (channel.buffer && port == BASE)
    {
        channel.buffer[index] = value;
    }
    complete();
}

/**
 * @brief Exercise one case.
 * @param[in] argc Argument count.
 * @param[in] argv Case name.
 * @return Zero for success.
 */
int
main(int argc, char **argv)
{
    cnor_x86_ata_t disk = {0};
    static uint8_t in[1024], out[1024];
    CHECK(argc == 2);
    disk.base = BASE;
    disk.control = CONTROL;
    channel.status = 0x40u;
    channel.delay = 40u;
    channel.identity[49] = 0x0200u;
    channel.identity[60] = SECTORS;
    for (size_t i = 0; i < sizeof(out); ++i)
    {
        out[i] = (uint8_t)(i * 7u);
    }
    if (!strcmp(argv[1], "transfer"))
    {
        CHECK(cnor_x86_ata_init(&disk) && channel.quiet);
        CHECK(disk.block.geometry.bytes == 512u && disk.block.geometry.count == SECTORS);
        CHECK(cnor_fs_block_write(&disk.block, SECTORS - 2u, 2, out, sizeof(out)));
        CHECK(channel.cached[SECTORS - 2u][1] == (out[2] | out[3] << 8u));
        CHECK(!channel.stored[SECTORS - 2u][1]);
        CHECK(cnor_fs_block_flush(&disk.block));
        CHECK(!memcmp(channel.stored, channel.cached, sizeof(channel.stored)));
        CHECK(cnor_fs_block_read(&disk.block, SECTORS - 2u, 2, in, sizeof(in)));
        CHECK(!memcmp(in, out, sizeof(in)) && !channel.cached[0][1]);
        CHECK(!cnor_fs_block_read(&disk.block, SECTORS, 1, in, sizeof(in)));
    }
    else if (!strcmp(argv[1], "large"))
    {
        channel.identity[61] = 0x0fffu;
        CHECK(cnor_x86_ata_init(&disk));
        CHECK(disk.block.geometry.count == (0x0fff0000u | SECTORS));
        CHECK(!cnor_fs_block_read(&disk.block, 0x0abcdef1u, 1, in, sizeof(in)));
        CHECK(channel.registers[3] == 0xf1u && channel.registers[4] == 0xdeu &&
              channel.registers[5] == 0xbcu && channel.registers[6] == 0xeau);
    }
    else if (!strcmp(argv[1], "absent"))
    {
        CHECK(!cnor_x86_ata_init(NULL));
        channel.status = 0xffu;
        CHECK(!cnor_x86_ata_init(&disk));
        channel.status = 0;
        CHECK(!cnor_x86_ata_init(&disk));
        channel.status = 0x40u;
        channel.failing = 0xecu;
        CHECK(!cnor_x86_ata_init(&disk));
        channel.failing = 0;
        channel.identity[49] = 0;
        CHECK(!cnor_x86_ata_init(&disk));
        channel.identity[49] = 0x0200u;
        channel.identity[60] = 0;
        CHECK(!cnor_x86_ata_init(&disk));
        channel.identity[60] = SECTORS;
        channel.identity[106] = 0x5000u;
        CHECK(!cnor_x86_ata_init(&disk));
        channel.identity[106] = 0x4000u;
        CHECK(cnor_x86_ata_init(&disk));
    }
    else
    {
        CHECK(!strcmp(argv[1], "failure"));
        CHECK(cnor_x86_ata_init(&disk));
        channel.failing = 0x20u;
        CHECK(!cnor_fs_block_read(&disk.block, 0, 1, in, sizeof(in)));
        channel.failing = 0x30u;
        CHECK(cnor_fs_block_read(&disk.block, 0, 1, in, sizeof(in)));
        CHECK(!cnor_fs_block_write(&disk.block, 0, 1, out, sizeof(out)));
        channel.failing = 0xe7u;
        CHECK(cnor_fs_block_write(&disk.block, 0, 1, out, sizeof(out)));
        CHECK(!cnor_fs_block_flush(&disk.block));
        channel.busy = UINT32_MAX;
        CHECK(!cnor_fs_block_read(&disk.block, 0, 1, in, sizeof(in)));
    }
    CHECK(!channel.violations);
    return 0;
}
