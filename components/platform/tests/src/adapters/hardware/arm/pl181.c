/**
 * @file
 * @brief Verify PL181 commands and block transfers on simulated registers.
 */
#include "adapters/hardware/arm/pl181/pl181.h"
#include "adapters/hardware/mmio.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdbool.h>

/**
 * @brief Base of the simulated registers.
 */
#ifndef BASE
#    define BASE 0x10005000u
#endif /* BASE */

/**
 * @brief Simulated controller with a card that answers every command.
 */
static struct
{
    /**
     * @brief Registers below the data queue.
     */
    lh_u32_t registers[32];
    /**
     * @brief Latched status bits.
     */
    lh_u32_t status;
    /**
     * @brief Status bits that the next command latches.
     */
    lh_u32_t outcome;
    /**
     * @brief Status bits that the end of a block latches.
     */
    lh_u32_t ending;
    /**
     * @brief Block on the card.
     */
    lh_u32_t block[128];
    /**
     * @brief Transferred words.
     */
    unsigned position;
    /**
     * @brief Whether a command has started a data phase.
     */
    bool started;
    /**
     * @brief Status reads since the last word.
     */
    unsigned reads;
    /**
     * @brief Accesses that lose data on a real controller.
     */
    unsigned violations;
} chip;

lh_u32_t
cnor_mmio_read32(lh_uaddr_t address)
{
    lh_u32_t offset = (lh_u32_t)(address - BASE);
    lh_u32_t control = chip.registers[0x2c / 4];
    if (offset == 0x34u)
    {
        lh_u32_t status = chip.status;
        /* A word is ready, or fits, only at every third look. */
        bool ready =
            chip.started && (control & 1u) && chip.position < 128u && chip.reads++ % 3u == 2u;
        status |= (control & 2u) ? (ready ? 0x200000u : 0u) : (ready ? 0u : 0x10000u);
        return status;
    }
    if (offset == 0x80u)
    {
        if (!(control & 2u) || chip.position == 128u || chip.reads % 3u)
        {
            ++chip.violations;
            return 0;
        }
        lh_u32_t value = chip.block[chip.position++];
        if (chip.position == 128u)
        {
            chip.status |= chip.ending;
        }
        return value;
    }
    return offset < 0x80u ? chip.registers[offset / 4u] : 0u;
}

void
cnor_mmio_write32(lh_uaddr_t address, lh_u32_t value)
{
    lh_u32_t offset = (lh_u32_t)(address - BASE);
    if (offset == 0x80u)
    {
        if (chip.registers[0x2c / 4] != 0x91u || chip.position == 128u || chip.reads % 3u)
        {
            ++chip.violations;
            return;
        }
        chip.block[chip.position++] = value;
        if (chip.position == 128u)
        {
            chip.status |= chip.ending;
        }
        return;
    }
    if (offset == 0x38u)
    {
        chip.status &= ~value;
        return;
    }
    chip.registers[offset / 4u] = value;
    if (offset == 0x0cu && value)
    {
        chip.status |= chip.outcome;
        chip.started = true;
    }
    if (offset == 0x2cu && value)
    {
        chip.position = 0;
        chip.reads = 0;
        /* A receiver that is enabled only after the command misses the first bits. */
        chip.violations += (value & 2u) ? chip.started : !chip.started;
        chip.violations += chip.registers[0x28 / 4] != 512u;
    }
    if (offset == 0x2cu && !value)
    {
        chip.started = false;
    }
}

/**
 * @brief Exercise one case.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    cnor_pl181_t host = {0};
    lh_u32_t words[4] = {0};
    static lh_u8_t data[512];
    lh_test_require(test, !cnor_pl181_init(NULL) && !cnor_pl181_init(&host));
    host.base = BASE;
    lh_test_require(test, cnor_pl181_init(&host));
    const cnor_fs_sd_transport_t *bus = &host.transport;
    lh_test_require(test, (chip.registers[0] & 3u) == 3u && chip.registers[1] == 0x1ffu);
    for (unsigned i = 0; i < 4u; ++i)
    {
        chip.registers[0x14 / 4 + i] = 0x1000u + i;
    }
    if (!strcmp(selected, "command"))
    {
        chip.outcome = 0x080u;
        lh_test_require(test, bus->command(bus->context, 0, 0, CNOR_FS_SD_RESPONSE_NONE, NULL));
        lh_test_require(test, chip.registers[3] == 0x400u);
        chip.outcome = 0x040u;
        lh_test_require(
            test, bus->command(bus->context, 13, 0xabcd0000u, CNOR_FS_SD_RESPONSE_SHORT, words));
        lh_test_require(test,
                        chip.registers[3] == (0x440u | 13u) && chip.registers[2] == 0xabcd0000u);
        lh_test_require(test, words[0] == 0x1000u && !words[1]);
        lh_test_require(test, bus->command(bus->context, 9, 0, CNOR_FS_SD_RESPONSE_LONG, words));
        lh_test_require(test, chip.registers[3] == (0x4c0u | 9u) && words[3] == 0x1003u);
        chip.outcome = 0x001u;
        lh_test_require(test, !bus->command(bus->context, 13, 0, CNOR_FS_SD_RESPONSE_SHORT, words));
        lh_test_require(test, bus->command(bus->context, 41, 0, CNOR_FS_SD_RESPONSE_OPEN, words));
        chip.outcome = 0x004u;
        lh_test_require(test, !bus->command(bus->context, 13, 0, CNOR_FS_SD_RESPONSE_SHORT, words));
        lh_test_require(test, !bus->command(bus->context, 41, 0, CNOR_FS_SD_RESPONSE_OPEN, words));
        chip.outcome = 0;
        lh_test_require(test, !bus->command(bus->context, 13, 0, CNOR_FS_SD_RESPONSE_SHORT, words));
        bus->accelerate(bus->context);
        lh_test_require(test, chip.registers[1] == 0x102u);
    }
    else if (!strcmp(selected, "transfer"))
    {
        chip.outcome = 0x040u;
        chip.ending = 0x500u;
        for (unsigned i = 0; i < 128u; ++i)
        {
            chip.block[i] = 0x01020304u * (i % 50u);
        }
        lh_test_require(test,
                        bus->receive(bus->context, 17, 7, data, words) && words[0] == 0x1000u);
        lh_test_require(test, data[4] == 4u && data[7] == 1u && data[8] == 8u &&
                                  !chip.registers[0x2c / 4]);
        memset(data, 0x6d, sizeof(data));
        data[508] = 1u;
        lh_test_require(test,
                        bus->send(bus->context, 24, 7, data, words) && !chip.registers[0x2c / 4]);
        lh_test_require(test, chip.block[0] == 0x6d6d6d6du && chip.block[127] == 0x6d6d6d01u);
    }
    else
    {
        lh_test_require(test, !strcmp(selected, "failure"));
        chip.outcome = 0x004u;
        lh_test_require(test, !bus->receive(bus->context, 17, 0, data, words) &&
                                  !chip.registers[0x2c / 4]);
        lh_test_require(test, !bus->send(bus->context, 24, 0, data, words));
        chip.started = false;
        chip.outcome = 0x040u;
        chip.ending = 0x002u;
        lh_test_require(test, !bus->receive(bus->context, 17, 0, data, words) &&
                                  !chip.registers[0x2c / 4]);
        lh_test_require(test,
                        !bus->send(bus->context, 24, 0, data, words) && !chip.registers[0x2c / 4]);
        chip.ending = 0;
        lh_test_require(test, !bus->receive(bus->context, 17, 0, data, words));
    }
    lh_test_require(test, !chip.violations);
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("pl181", "command", run_case),
    lh_test_entry_initializer("pl181", "transfer", run_case),
    lh_test_entry_initializer("pl181", "failure", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
