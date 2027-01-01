/**
 * @file
 * @brief Verify the polled ATA disk on simulated ports.
 */
#include "adapters/hardware/x86/ata/ata.h"
#include "adapters/hardware/x86/port.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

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
    lh_u16_t stored[SECTORS][256];
    /**
     * @brief Sector contents as the disk reports them.
     */
    lh_u16_t cached[SECTORS][256];
    /**
     * @brief Identification answer.
     */
    lh_u16_t identity[256];
    /**
     * @brief Written task file registers.
     */
    lh_u8_t registers[8];
    /**
     * @brief Current status, without the busy bit.
     */
    lh_u8_t status;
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
    lh_u16_t *buffer;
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
    lh_u8_t failing;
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
    lh_u32_t sector = channel.registers[3] | (lh_u32_t)channel.registers[4] << 8u |
                      (lh_u32_t)channel.registers[5] << 16u |
                      (lh_u32_t)(channel.registers[6] & 0x0fu) << 24u;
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
    lh_u16_t value = channel.buffer && port == BASE ? channel.buffer[index] : 0u;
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
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    memset(&channel, 0, sizeof(channel));
    cnor_x86_ata_t disk = {0};
    static lh_u8_t in[1024], out[1024];
    disk.base = BASE;
    disk.control = CONTROL;
    channel.status = 0x40u;
    channel.delay = 40u;
    channel.identity[49] = 0x0200u;
    channel.identity[60] = SECTORS;
    for (lh_usize_t i = 0; i < sizeof(out); ++i)
    {
        out[i] = (lh_u8_t)(i * 7u);
    }
    if (!strcmp(selected, "transfer"))
    {
        lh_test_require(test, cnor_x86_ata_init(&disk) && channel.quiet);
        lh_test_require(test,
                        disk.block.geometry.bytes == 512u && disk.block.geometry.count == SECTORS);
        lh_test_require(test, cnor_fs_block_write(&disk.block, SECTORS - 2u, 2, out, sizeof(out)));
        lh_test_require(test, channel.cached[SECTORS - 2u][1] == (out[2] | out[3] << 8u));
        lh_test_require(test, !channel.stored[SECTORS - 2u][1]);
        lh_test_require(test, cnor_fs_block_flush(&disk.block));
        lh_test_require(test, !memcmp(channel.stored, channel.cached, sizeof(channel.stored)));
        lh_test_require(test, cnor_fs_block_read(&disk.block, SECTORS - 2u, 2, in, sizeof(in)));
        lh_test_require(test, !memcmp(in, out, sizeof(in)) && !channel.cached[0][1]);
        lh_test_require(test, !cnor_fs_block_read(&disk.block, SECTORS, 1, in, sizeof(in)));
    }
    else if (!strcmp(selected, "large"))
    {
        channel.identity[61] = 0x0fffu;
        lh_test_require(test, cnor_x86_ata_init(&disk));
        lh_test_require(test, disk.block.geometry.count == (0x0fff0000u | SECTORS));
        lh_test_require(test, !cnor_fs_block_read(&disk.block, 0x0abcdef1u, 1, in, sizeof(in)));
        lh_test_require(test, channel.registers[3] == 0xf1u && channel.registers[4] == 0xdeu &&
                                  channel.registers[5] == 0xbcu && channel.registers[6] == 0xeau);
    }
    else if (!strcmp(selected, "absent"))
    {
        lh_test_require(test, !cnor_x86_ata_init(NULL));
        channel.status = 0xffu;
        lh_test_require(test, !cnor_x86_ata_init(&disk));
        channel.status = 0;
        lh_test_require(test, !cnor_x86_ata_init(&disk));
        channel.status = 0x40u;
        channel.failing = 0xecu;
        lh_test_require(test, !cnor_x86_ata_init(&disk));
        channel.failing = 0;
        channel.identity[49] = 0;
        lh_test_require(test, !cnor_x86_ata_init(&disk));
        channel.identity[49] = 0x0200u;
        channel.identity[60] = 0;
        lh_test_require(test, !cnor_x86_ata_init(&disk));
        channel.identity[60] = SECTORS;
        channel.identity[106] = 0x5000u;
        lh_test_require(test, !cnor_x86_ata_init(&disk));
        channel.identity[106] = 0x4000u;
        lh_test_require(test, cnor_x86_ata_init(&disk));
    }
    else
    {
        lh_test_require(test, !strcmp(selected, "failure"));
        lh_test_require(test, cnor_x86_ata_init(&disk));
        channel.failing = 0x20u;
        lh_test_require(test, !cnor_fs_block_read(&disk.block, 0, 1, in, sizeof(in)));
        channel.failing = 0x30u;
        lh_test_require(test, cnor_fs_block_read(&disk.block, 0, 1, in, sizeof(in)));
        lh_test_require(test, !cnor_fs_block_write(&disk.block, 0, 1, out, sizeof(out)));
        channel.failing = 0xe7u;
        lh_test_require(test, cnor_fs_block_write(&disk.block, 0, 1, out, sizeof(out)));
        lh_test_require(test, !cnor_fs_block_flush(&disk.block));
        channel.busy = UINT32_MAX;
        lh_test_require(test, !cnor_fs_block_read(&disk.block, 0, 1, in, sizeof(in)));
    }
    lh_test_require(test, !channel.violations);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("ata", "transfer", run_case),
    lh_test_entry_initializer("ata", "large", run_case),
    lh_test_entry_initializer("ata", "absent", run_case),
    lh_test_entry_initializer("ata", "failure", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
