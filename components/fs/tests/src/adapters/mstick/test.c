/**
 * @file
 * @brief Independent Memory Stick PRO packet peer and capacity/transfer regressions.
 */
#include "cnor/fs/mstick/pro.h"
#include "cnor/fs/mstick/attributes.h"
#include "cnor/test/list.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include <lh/test/check.h>
#include <lh/test/entry/initializer.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Independent scripted peer with a two-sector attribute directory.
 */
struct peer
{
    /** 
     * @brief Synthetic attribute space, with system information crossing a sector.
     */
    lh_u8_t attributes[1024];
    /**
     * @brief Last command interrupt flags.
     */
    lh_u8_t flags;
    /**
     * @brief Current command, either attribute or user read.
     */
    lh_u8_t command;
    /**
     * @brief Current logical unit.
     */
    lh_u32_t lba;
    /**
     * @brief Units remaining in the active command.
     */
    lh_u32_t remaining;
    /**
     * @brief Number of user read commands observed.
     */
    unsigned read_commands;
    /**
     * @brief Number of user units delivered.
     */
    unsigned reads;
    /**
     * @brief True after correct identity register window selection.
     */
    lh_bool_t window;
    /**
     * @brief Return an invalid card type.
     */
    lh_bool_t wrong_type;
    /**
     * @brief Fail user data packet delivery.
     */
    lh_bool_t fail_read;
    /**
     * @brief Return card error response to a user read command.
     */
    lh_bool_t reject;
};
/**
 * @brief Alias for one scripted protocol peer.
 */
typedef struct peer peer_t;

/**
 * @brief Write big-endian fixture bytes.
 * @param[out] data Two destination bytes.
 * @param[in] value Test value.
 */
static void
put16(lh_u8_t *data, lh_u16_t value)
{
    data[0] = (lh_u8_t)(value >> 8u);
    data[1] = (lh_u8_t)value;
}

/**
 * @brief Write a big-endian fixture double word.
 * @param[out] data Four destination bytes.
 * @param[in] value Test value.
 */
static void
put32(lh_u8_t *data, lh_u32_t value)
{
    put16(data, (lh_u16_t)(value >> 16u));
    put16(data + 2, (lh_u16_t)value);
}

/**
 * @brief Initialize independently encoded attributes and ready state.
 * @param[out] peer Fresh scripted card.
 */
static void
fixture(peer_t *peer)
{
    memset(peer, 0, sizeof(*peer));
    peer->flags = 0x80;
    put16(peer->attributes, 0xa5c3);
    peer->attributes[4] = 1;
    put32(peer->attributes + 16, 500);
    put32(peer->attributes + 20, 96);
    peer->attributes[24] = 0x10;
    put16(peer->attributes + 502, 32);
    put16(peer->attributes + 504, 4096);
    put16(peer->attributes + 506, 4096);
    put16(peer->attributes + 544, 512);
}

/**
 * @brief Respond to valid TPC packets using independent command framing checks.
 * @param[in,out] context Scripted peer.
 * @param[in] tpc Transport command.
 * @param[in] tx Write payload or null.
 * @param[out] rx Read payload or null.
 * @param[in] bytes Packet length.
 * @return true for valid complete scripted transfer.
 */
static lh_bool_t
exchange(void *context, lh_u8_t tpc, const lh_u8_t *tx, lh_u8_t *rx, lh_usize_t bytes)
{
    peer_t *peer = context;
    switch (tpc)
    {
    case 0x7:
        if (!rx || tx || bytes != 1)
        {
            return false;
        }
        rx[0] = peer->flags;
        return true;
    case 0x8:
        if (!tx || rx || bytes != 4 || tx[0] != 4 || tx[1] != 4 || tx[2] || tx[3])
        {
            return false;
        }
        peer->window = true;
        return true;
    case 0x4:
        if (!peer->window || !rx || tx || bytes != 4)
        {
            return false;
        }
        memset(rx, 0, bytes);
        rx[0] = peer->wrong_type ? 0 : 1;
        return true;
    case 0x9:
        if (!tx || rx || bytes != 7 || peer->remaining)
        {
            return false;
        }
        peer->command = tx[0];
        peer->remaining = ((lh_u32_t)tx[1] << 8u) | tx[2];
        peer->lba =
            ((lh_u32_t)tx[3] << 24u) | ((lh_u32_t)tx[4] << 16u) | ((lh_u32_t)tx[5] << 8u) | tx[6];
        if (!peer->remaining || (peer->command != 0x20 && peer->command != 0x24))
        {
            return false;
        }
        if (peer->command == 0x20)
        {
            ++peer->read_commands;
            if (peer->reject)
            {
                peer->flags = 0xc0;
                peer->remaining = 0;
                return true;
            }
        }
        peer->flags = 0x20;
        return true;
    case 0x2:
        if (!rx || tx || bytes != 512 || !peer->remaining)
        {
            return false;
        }
        if (peer->command == 0x24)
        {
            if (peer->lba >= 2)
            {
                return false;
            }
            memcpy(rx, peer->attributes + peer->lba * 512u, bytes);
        }
        else
        {
            if (peer->fail_read)
            {
                return false;
            }
            ++peer->reads;
            memset(rx, (lh_u8_t)peer->lba, bytes);
        }
        ++peer->lba;
        --peer->remaining;
        peer->flags = peer->remaining ? 0x20 : 0x80;
        return true;
    default:
        return false;
    }
}

/**
 * @brief Run the selected card protocol regression.
 * @param[in,out] test Running test; its name selects the case.
 */
static void
run_case(lh_test_t *test)
{
    const char *selected = lh_test_entry_get_name(lh_test_get_entry(test));
    peer_t peer;
    fixture(&peer);
    cnor_fs_mstick_transport_t transport = {exchange, &peer};
    cnor_fs_mstick_pro_t card;
    if (!strcmp(selected, "signature"))
    {
        peer.attributes[0] = 0;
    }
    else if (!strcmp(selected, "duplicate"))
    {
        peer.attributes[4] = 2;
        memcpy(peer.attributes + 28, peer.attributes + 16, 12);
    }
    else if (!strcmp(selected, "attribute_bounds"))
    {
        put32(peer.attributes + 16, UINT32_MAX);
    }
    else if (!strcmp(selected, "geometry"))
    {
        put16(peer.attributes + 544, 1024);
    }
    else if (!strcmp(selected, "identity"))
    {
        peer.wrong_type = true;
    }
    else if (!strcmp(selected, "ready_timeout"))
    {
        peer.flags = 0;
    }
    else
    {
        lh_test_require(test, cnor_fs_mstick_pro_init(&card, &transport));
        lh_test_require(test, card.block.geometry.bytes == 512 &&
                                  card.block.geometry.count == 131072 && !card.block.write);
        lh_u8_t data[1536];
        if (!strcmp(selected, "read"))
        {
            lh_test_require(test, cnor_fs_block_read(&card.block, 1000, 3, data, sizeof(data)));
            lh_test_require(test, peer.read_commands == 1 && peer.reads == 3);
            for (lh_usize_t i = 0; i < sizeof(data); ++i)
            {
                lh_test_require(test, data[i] == (lh_u8_t)(1000 + i / 512));
            }
            lh_test_require(test, !cnor_fs_block_read(&card.block, 131071, 2, data, sizeof(data)));
            lh_test_require(test, !cnor_fs_block_write(&card.block, 0, 1, data, sizeof(data)));
            lh_test_require(test, peer.read_commands == 1);
            return;
        }
        if (!strcmp(selected, "transfer_failure"))
        {
            peer.fail_read = true;
        }
        else if (!strcmp(selected, "reject"))
        {
            peer.reject = true;
        }
        else
        {
            lh_test_require(test, !"a known case");
        }
        lh_test_require(test,
                        !cnor_fs_block_read(&card.block, 1, 1, data, sizeof(data)) && !card.ready);
        peer.fail_read = false;
        peer.reject = false;
        lh_test_require(test, !cnor_fs_block_read(&card.block, 1, 1, data, sizeof(data)) &&
                                  peer.read_commands == 1);
        return;
    }
    lh_test_require(test, !cnor_fs_mstick_pro_init(&card, &transport));
}

/**
 * @brief Cases of this program.
 */
const lh_test_entry_t cnor_test_list[] = {
    lh_test_entry_initializer("fs.mstick", "read", run_case),
    lh_test_entry_initializer("fs.mstick", "signature", run_case),
    lh_test_entry_initializer("fs.mstick", "duplicate", run_case),
    lh_test_entry_initializer("fs.mstick", "attribute_bounds", run_case),
    lh_test_entry_initializer("fs.mstick", "geometry", run_case),
    lh_test_entry_initializer("fs.mstick", "identity", run_case),
    lh_test_entry_initializer("fs.mstick", "ready_timeout", run_case),
    lh_test_entry_initializer("fs.mstick", "transfer_failure", run_case),
    lh_test_entry_initializer("fs.mstick", "reject", run_case),
};

/**
 * @brief Number of cases.
 */
const lh_usize_t cnor_test_list_count = sizeof(cnor_test_list) / sizeof(cnor_test_list[0]);
