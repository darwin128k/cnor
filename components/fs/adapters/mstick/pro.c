/**
 * @file
 * @brief Bounded read-only Memory Stick PRO command sequencing.
 */
#include "cnor/fs/mstick/pro.h"
#include "cnor/fs/mstick/attributes.h"
#include "cnor/fs/mstick/format.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/size/limits.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Wait for one unambiguous card interrupt state.
 * @param[in] transport Live controller transport.
 * @param[in] expected Required buffer-request or command-end flag.
 * @return true on requested state without a card error.
 */
static lh_bool_t
wait_card(const cnor_fs_mstick_transport_t *transport, lh_u8_t expected)
{
    for (lh_u32_t i = 0; i < CNOR_FS_MSTICK_POLL_LIMIT; ++i)
    {
        lh_u8_t flags;
        if (!transport->exchange(transport->context, CNOR_FS_MSTICK_TPC_INT, lh_null, &flags,
                                 sizeof(flags)) ||
            (flags & (CNOR_FS_MSTICK_INT_ERROR | CNOR_FS_MSTICK_INT_REJECT)))
        {
            return lh_bool_false;
        }
        lh_u8_t state = flags & (CNOR_FS_MSTICK_INT_REQUEST | CNOR_FS_MSTICK_INT_END);
        if (state)
        {
            return state == expected;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Send a bounded read command and drain precisely its requested data units.
 * @param[in] transport Live controller.
 * @param[in] command Data or attribute read opcode.
 * @param[in] first Starting logical unit.
 * @param[in] count Nonzero bounded unit count.
 * @param[out] data Writable complete data-unit buffer.
 * @return true only after all requested units and a final command end.
 */
static lh_bool_t
read_units(const cnor_fs_mstick_transport_t *transport, lh_u8_t command, lh_u32_t first,
           lh_u16_t count, lh_u8_t *data)
{
    lh_u8_t packet[CNOR_FS_MSTICK_COMMAND_BYTES];
    packet[0] = command;
    lh_bit_pack_be16(count, packet + 1);
    lh_bit_pack_be32(first, packet + 1 + sizeof(count));
    if (!transport->exchange(transport->context, CNOR_FS_MSTICK_TPC_EXT_CMD, packet, lh_null,
                             sizeof(packet)))
    {
        return lh_bool_false;
    }
    for (lh_u32_t i = 0; i < count; ++i)
    {
        if (!wait_card(transport, CNOR_FS_MSTICK_INT_REQUEST) ||
            !transport->exchange(transport->context, CNOR_FS_MSTICK_TPC_LONG_READ, lh_null,
                                 data + (lh_usize_t)i * CNOR_FS_MSTICK_SECTOR,
                                 CNOR_FS_MSTICK_SECTOR))
        {
            return lh_bool_false;
        }
    }
    return wait_card(transport, CNOR_FS_MSTICK_INT_END);
}

/**
 * @brief Read the needed prefix from a system information attribute.
 * @param[in] transport Live card.
 * @param[out] sectors Advertised user sector count.
 * @return true for a validated attribute directory and geometry.
 */
static lh_bool_t
capacity(const cnor_fs_mstick_transport_t *transport, lh_u32_t *sectors)
{
    lh_u8_t unit[CNOR_FS_MSTICK_SECTOR];
    lh_u8_t info[CNOR_FS_MSTICK_SYSINFO_BYTES];
    lh_u32_t offset;
    if (!read_units(transport, CNOR_FS_MSTICK_CMD_ATTRIBUTES, 0, 1, unit) ||
        !cnor_fs_mstick_system_offset(unit, &offset))
    {
        return lh_bool_false;
    }
    lh_u32_t first = offset / CNOR_FS_MSTICK_SECTOR;
    lh_u32_t within = offset % CNOR_FS_MSTICK_SECTOR;
    if (first && !read_units(transport, CNOR_FS_MSTICK_CMD_ATTRIBUTES, first, 1, unit))
    {
        return lh_bool_false;
    }
    lh_usize_t done = 0;
    while (done < sizeof(info))
    {
        while (within < CNOR_FS_MSTICK_SECTOR && done < sizeof(info))
        {
            info[done++] = unit[within++];
        }
        if (done < sizeof(info))
        {
            within = 0;
            if (!read_units(transport, CNOR_FS_MSTICK_CMD_ATTRIBUTES, ++first, 1, unit))
            {
                return lh_bool_false;
            }
        }
    }
    return cnor_fs_mstick_system_capacity(info, sectors);
}

/**
 * @brief Read validated logical blocks via the card protocol.
 * @param[in,out] context Live card state.
 * @param[in] first First user-data sector.
 * @param[in] count Requested sector count.
 * @param[out] data Writable complete buffer.
 * @return true on full transfer; errors seal the card until power-cycle and initialization.
 */
static lh_bool_t
read_blocks(void *context, lh_u64_t first, lh_usize_t count, lh_u8_t *data)
{
    cnor_fs_mstick_pro_t *card = context;
    if (!card || !card->ready || !count || !data || first >= card->block.geometry.count ||
        count > card->block.geometry.count - first ||
        count > LH_USIZE_T_MAX / CNOR_FS_MSTICK_SECTOR)
    {
        return lh_bool_false;
    }
    while (count)
    {
        lh_u16_t batch =
            (lh_u16_t)(count > CNOR_FS_MSTICK_MAX_COUNT ? CNOR_FS_MSTICK_MAX_COUNT : count);
        if (!read_units(card->transport, CNOR_FS_MSTICK_CMD_READ, (lh_u32_t)first, batch, data))
        {
            card->ready = lh_bool_false;
            return lh_bool_false;
        }
        first += batch;
        count -= batch;
        data += (lh_usize_t)batch * CNOR_FS_MSTICK_SECTOR;
    }
    return lh_bool_true;
}

lh_bool_t
cnor_fs_mstick_pro_init(cnor_fs_mstick_pro_t *card, const cnor_fs_mstick_transport_t *transport)
{
    lh_u8_t window[CNOR_FS_MSTICK_WINDOW_BYTES] = {CNOR_FS_MSTICK_ID_OFFSET,
                                                   CNOR_FS_MSTICK_ID_BYTES, 0, 0};
    lh_u8_t id[CNOR_FS_MSTICK_ID_BYTES];
    lh_u32_t sectors;
    if (!card || !transport || !transport->exchange)
    {
        return lh_bool_false;
    }
    card->ready = lh_bool_false;
    if (!wait_card(transport, CNOR_FS_MSTICK_INT_END) ||
        !transport->exchange(transport->context, CNOR_FS_MSTICK_TPC_WINDOW, window, lh_null,
                             sizeof(window)) ||
        !transport->exchange(transport->context, CNOR_FS_MSTICK_TPC_REG_READ, lh_null, id,
                             sizeof(id)) ||
        id[0] != CNOR_FS_MSTICK_ID_TYPE || id[CNOR_FS_MSTICK_ID_CATEGORY] ||
        id[CNOR_FS_MSTICK_ID_CLASS] || !capacity(transport, &sectors))
    {
        return lh_bool_false;
    }
    card->transport = transport;
    card->block.geometry.bytes = CNOR_FS_MSTICK_SECTOR;
    card->block.geometry.count = sectors;
    card->block.read = read_blocks;
    card->block.write = lh_null;
    card->block.flush = lh_null;
    card->block.context = card;
    card->ready = lh_bool_true;
    return lh_bool_true;
}
