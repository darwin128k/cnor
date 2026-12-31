/**
 * @file
 * @brief Verify PL181 commands and block transfers on simulated registers.
 */
#include "adapters/hardware/arm/pl181/pl181.h"
#include "adapters/hardware/mmio.h"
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
    uint32_t registers[32];
    /**
     * @brief Latched status bits.
     */
    uint32_t status;
    /**
     * @brief Status bits that the next command latches.
     */
    uint32_t outcome;
    /**
     * @brief Status bits that the end of a block latches.
     */
    uint32_t ending;
    /**
     * @brief Block on the card.
     */
    uint32_t block[128];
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
    uint32_t offset = (uint32_t)(address - BASE);
    uint32_t control = chip.registers[0x2c / 4];
    if (offset == 0x34u)
    {
        uint32_t status = chip.status;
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
        uint32_t value = chip.block[chip.position++];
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
    uint32_t offset = (uint32_t)(address - BASE);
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
 * @param[in] argc Argument count.
 * @param[in] argv Case name.
 * @return Zero for success.
 */
int
main(int argc, char **argv)
{
    cnor_pl181_t host = {0};
    uint32_t words[4] = {0};
    static uint8_t data[512];
    CHECK(argc == 2);
    CHECK(!cnor_pl181_init(NULL) && !cnor_pl181_init(&host));
    host.base = BASE;
    CHECK(cnor_pl181_init(&host));
    const cnor_fs_sd_transport_t *bus = &host.transport;
    CHECK((chip.registers[0] & 3u) == 3u && chip.registers[1] == 0x1ffu);
    for (unsigned i = 0; i < 4u; ++i)
    {
        chip.registers[0x14 / 4 + i] = 0x1000u + i;
    }
    if (!strcmp(argv[1], "command"))
    {
        chip.outcome = 0x080u;
        CHECK(bus->command(bus->context, 0, 0, CNOR_FS_SD_RESPONSE_NONE, NULL));
        CHECK(chip.registers[3] == 0x400u);
        chip.outcome = 0x040u;
        CHECK(bus->command(bus->context, 13, 0xabcd0000u, CNOR_FS_SD_RESPONSE_SHORT, words));
        CHECK(chip.registers[3] == (0x440u | 13u) && chip.registers[2] == 0xabcd0000u);
        CHECK(words[0] == 0x1000u && !words[1]);
        CHECK(bus->command(bus->context, 9, 0, CNOR_FS_SD_RESPONSE_LONG, words));
        CHECK(chip.registers[3] == (0x4c0u | 9u) && words[3] == 0x1003u);
        chip.outcome = 0x001u;
        CHECK(!bus->command(bus->context, 13, 0, CNOR_FS_SD_RESPONSE_SHORT, words));
        CHECK(bus->command(bus->context, 41, 0, CNOR_FS_SD_RESPONSE_OPEN, words));
        chip.outcome = 0x004u;
        CHECK(!bus->command(bus->context, 13, 0, CNOR_FS_SD_RESPONSE_SHORT, words));
        CHECK(!bus->command(bus->context, 41, 0, CNOR_FS_SD_RESPONSE_OPEN, words));
        chip.outcome = 0;
        CHECK(!bus->command(bus->context, 13, 0, CNOR_FS_SD_RESPONSE_SHORT, words));
        bus->accelerate(bus->context);
        CHECK(chip.registers[1] == 0x102u);
    }
    else if (!strcmp(argv[1], "transfer"))
    {
        chip.outcome = 0x040u;
        chip.ending = 0x500u;
        for (unsigned i = 0; i < 128u; ++i)
        {
            chip.block[i] = 0x01020304u * (i % 50u);
        }
        CHECK(bus->receive(bus->context, 17, 7, data, words) && words[0] == 0x1000u);
        CHECK(data[4] == 4u && data[7] == 1u && data[8] == 8u && !chip.registers[0x2c / 4]);
        memset(data, 0x6d, sizeof(data));
        data[508] = 1u;
        CHECK(bus->send(bus->context, 24, 7, data, words) && !chip.registers[0x2c / 4]);
        CHECK(chip.block[0] == 0x6d6d6d6du && chip.block[127] == 0x6d6d6d01u);
    }
    else
    {
        CHECK(!strcmp(argv[1], "failure"));
        chip.outcome = 0x004u;
        CHECK(!bus->receive(bus->context, 17, 0, data, words) && !chip.registers[0x2c / 4]);
        CHECK(!bus->send(bus->context, 24, 0, data, words));
        chip.started = false;
        chip.outcome = 0x040u;
        chip.ending = 0x002u;
        CHECK(!bus->receive(bus->context, 17, 0, data, words) && !chip.registers[0x2c / 4]);
        CHECK(!bus->send(bus->context, 24, 0, data, words) && !chip.registers[0x2c / 4]);
        chip.ending = 0;
        CHECK(!bus->receive(bus->context, 17, 0, data, words));
    }
    CHECK(!chip.violations);
    return 0;
}
