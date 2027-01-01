/**
 * @file
 * @brief Verify SD card identification, addressing and failure reports on a simulated card.
 */
#include "cnor/fs/sd/card.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Number of stored blocks of the simulated card; the capacity may be larger.
 */
#ifndef BLOCKS
#    define BLOCKS 8u
#endif /* BLOCKS */

/**
 * @brief Simulated card with its bus.
 */
struct card
{
    /**
     * @brief First stored blocks.
     */
    lh_u8_t data[BLOCKS][512];
    /**
     * @brief Card-specific data.
     */
    lh_u32_t csd[4];
    /**
     * @brief Whether the card knows the voltage check.
     */
    bool modern;
    /**
     * @brief Whether the card counts in blocks.
     */
    bool blocks;
    /**
     * @brief Start polls without success.
     */
    unsigned starting;
    /**
     * @brief Status polls while a block is being stored.
     */
    unsigned storing;
    /**
     * @brief Remaining busy polls.
     */
    unsigned busy;
    /**
     * @brief Command that does not get an answer, or 255.
     */
    unsigned silent;
    /**
     * @brief Error bits of the next status answer.
     */
    lh_u32_t error;
    /**
     * @brief Echo of the voltage check.
     */
    lh_u32_t echo;
    /**
     * @brief Bus address, zero before it is chosen.
     */
    lh_u32_t address;
    /**
     * @brief Whether the last command announced an application command.
     */
    bool application;
    /**
     * @brief Whether the card is selected.
     */
    bool selected;
    /**
     * @brief Whether the fast clock is on.
     */
    bool fast;
};

/**
 * @brief Build a status word in the transfer state.
 * @param[in,out] card Simulated card.
 * @return Status with a pending error, cleared by this report.
 */
static lh_u32_t
status(struct card *card)
{
    lh_u32_t result = card->error | (card->busy ? 7u << 9u : (4u << 9u) | 0x100u);
    card->error = 0;
    return result;
}

/**
 * @brief Answer one command.
 * @param[in,out] context Simulated card.
 * @param[in] index Command number.
 * @param[in] argument Command argument.
 * @param[in] kind Form of the answer.
 * @param[out] response Answer.
 * @return false for a silent card.
 */
static lh_bool_t
command(void *context, lh_u8_t index, lh_u32_t argument, cnor_fs_sd_response_t kind,
        lh_u32_t *response)
{
    struct card *card = context;
    bool application = card->application;
    card->application = false;
    if (index == card->silent)
    {
        return false;
    }
    if (application)
    {
        *response = 0x00ff8000u;
        if (index != 41u || kind != CNOR_FS_SD_RESPONSE_OPEN ||
            !!(argument & 0x40000000u) != card->modern)
        {
            return false;
        }
        if (!card->starting)
        {
            *response |= 0x80000000u | (card->blocks ? 0x40000000u : 0u);
            return true;
        }
        --card->starting;
        return true;
    }
    switch (index)
    {
    case 0:
        return kind == CNOR_FS_SD_RESPONSE_NONE && !response;
    case 8:
        if (!card->modern)
        {
            card->error = 1u << 22u;
            return false;
        }
        *response = card->echo;
        return argument == 0x1aau;
    case 55:
        card->application = true;
        *response = status(card);
        return true;
    case 2:
        memset(response, 0, 4u * sizeof(*response));
        return kind == CNOR_FS_SD_RESPONSE_LONG;
    case 3:
        card->address = 0x45670000u;
        *response = card->address | 0x500u;
        return true;
    case 9:
        memcpy(response, card->csd, sizeof(card->csd));
        return kind == CNOR_FS_SD_RESPONSE_LONG && argument == card->address;
    case 7:
        card->selected = argument == card->address;
        *response = status(card);
        return card->selected;
    case 13:
        *response = status(card);
        card->busy -= card->busy != 0;
        return argument == card->address;
    case 16:
        *response = status(card);
        return card->selected && argument == 512u;
    default:
        return false;
    }
}

/**
 * @brief Locate the block of a transfer.
 * @param[in] card Simulated card.
 * @param[in] argument Address as the card counts.
 * @return Block index, or BLOCKS for an invalid request.
 */
static lh_u32_t
locate(const struct card *card, lh_u32_t argument)
{
    lh_u32_t block = card->blocks ? argument : argument / 512u;
    return !card->selected || !card->fast || card->busy || (!card->blocks && argument % 512u) ||
                   block >= BLOCKS
               ? BLOCKS
               : block;
}

/**
 * @brief Hand out one block.
 * @param[in,out] context Simulated card.
 * @param[in] index Command number.
 * @param[in] argument Address as the card counts.
 * @param[out] data Block.
 * @param[out] response Card status.
 * @return true for a valid request.
 */
static lh_bool_t
receive(void *context, lh_u8_t index, lh_u32_t argument, lh_u8_t *data, lh_u32_t *response)
{
    struct card *card = context;
    lh_u32_t block = locate(card, argument);
    if (index != 17u || block == BLOCKS || index == card->silent)
    {
        return false;
    }
    memcpy(data, card->data[block], 512);
    *response = status(card);
    return true;
}

/**
 * @brief Take one block and become busy.
 * @param[in,out] context Simulated card.
 * @param[in] index Command number.
 * @param[in] argument Address as the card counts.
 * @param[in] data Block.
 * @param[out] response Card status.
 * @return true for a valid request.
 */
static lh_bool_t
send(void *context, lh_u8_t index, lh_u32_t argument, const lh_u8_t *data, lh_u32_t *response)
{
    struct card *card = context;
    lh_u32_t block = locate(card, argument);
    if (index != 24u || block == BLOCKS)
    {
        return false;
    }
    memcpy(card->data[block], data, 512);
    *response = status(card);
    card->busy = card->storing;
    return true;
}

/**
 * @brief Note the clock change.
 * @param[in,out] context Simulated card.
 */
static void
accelerate(void *context)
{
    ((struct card *)context)->fast = true;
}

/**
 * @brief Exercise one case.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    static struct card card;
    cnor_fs_sd_transport_t bus = {command, receive, send, accelerate, &card};
    cnor_fs_sd_card_t disk;
    static lh_u8_t in[1024], out[1024];
    /* 64 MiB: 4096 units of 32 blocks with a block length exponent of 9. */
    card.csd[1] = 9u << 16u | (4095u >> 2u);
    card.csd[2] = (4095u & 3u) << 30u | 3u << 15u;
    card.modern = true;
    card.echo = 0x1aau;
    card.silent = 255u;
    card.starting = 3u;
    card.storing = 5u;
    memset(out, 0x5a, sizeof(out));
    if (!strcmp(selected, "standard") || !strcmp(selected, "old"))
    {
        card.modern = strcmp(selected, "old") != 0;
        lh_test_require(test, cnor_fs_sd_card_init(&disk, &bus));
        lh_test_require(test,
                        disk.block.geometry.bytes == 512u && disk.block.geometry.count == 131072u);
        lh_test_require(test, cnor_fs_block_write(&disk.block, 3, 2, out, sizeof(out)));
        lh_test_require(test,
                        !card.busy && !memcmp(card.data[3], out, sizeof(out)) && !card.data[5][0]);
        lh_test_require(test, cnor_fs_block_read(&disk.block, 4, 1, in, sizeof(in)) &&
                                  !memcmp(in, out, 512));
        lh_test_require(test, cnor_fs_block_flush(&disk.block));
    }
    else if (!strcmp(selected, "high"))
    {
        card.blocks = true;
        card.csd[0] = 1u << 30u;
        card.csd[1] = 1u;
        card.csd[2] = 0x0002u << 16u;
        lh_test_require(test, cnor_fs_sd_card_init(&disk, &bus));
        lh_test_require(test, disk.block.geometry.count == 0x10003ull * 1024u);
        lh_test_require(test, cnor_fs_block_write(&disk.block, 7, 1, out, sizeof(out)));
        lh_test_require(test, !memcmp(card.data[7], out, 512));
    }
    else if (!strcmp(selected, "absent"))
    {
        static const unsigned commands[] = {0, 55, 41, 2, 3, 9, 7, 13, 16};
        for (lh_usize_t i = 0; i < sizeof(commands) / sizeof(commands[0]); ++i)
        {
            card.silent = commands[i];
            lh_test_require(test, !cnor_fs_sd_card_init(&disk, &bus));
        }
        card.silent = 255u;
        card.echo = 0x1abu;
        lh_test_require(test, !cnor_fs_sd_card_init(&disk, &bus));
        card.echo = 0x1aau;
        card.starting = UINT32_MAX;
        lh_test_require(test, !cnor_fs_sd_card_init(&disk, &bus));
        card.starting = 0;
        card.csd[0] = 2u << 30u;
        lh_test_require(test, !cnor_fs_sd_card_init(&disk, &bus));
        card.csd[0] = 0;
        card.csd[1] = 8u << 16u;
        lh_test_require(test, !cnor_fs_sd_card_init(&disk, &bus));
        bus.send = NULL;
        lh_test_require(test,
                        !cnor_fs_sd_card_init(&disk, &bus) && !cnor_fs_sd_card_init(&disk, NULL));
    }
    else
    {
        lh_test_require(test, !strcmp(selected, "failure"));
        lh_test_require(test, cnor_fs_sd_card_init(&disk, &bus));
        card.error = 1u << 21u;
        lh_test_require(test, !cnor_fs_block_read(&disk.block, 0, 1, in, sizeof(in)));
        card.error = 1u << 26u;
        lh_test_require(test, !cnor_fs_block_write(&disk.block, 0, 1, out, sizeof(out)));
        card.busy = 0;
        card.error = 1u << 19u;
        lh_test_require(test,
                        !cnor_fs_block_flush(&disk.block) && cnor_fs_block_flush(&disk.block));
        card.storing = UINT32_MAX;
        lh_test_require(test, !cnor_fs_block_write(&disk.block, 0, 1, out, sizeof(out)));
        card.busy = 0;
        card.silent = 17u;
        lh_test_require(test, !cnor_fs_block_read(&disk.block, 0, 1, in, sizeof(in)));
    }
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.sd", "standard", run_case),
    lh_test_entry_initializer("fs.sd", "old", run_case),
    lh_test_entry_initializer("fs.sd", "high", run_case),
    lh_test_entry_initializer("fs.sd", "absent", run_case),
    lh_test_entry_initializer("fs.sd", "failure", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
