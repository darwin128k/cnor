/**
 * @file
 * @brief Bounded read-only Memory Stick PRO command sequencing.
 */
#include "adapters/storage/mstick/pro.h"
#include "adapters/storage/mstick/attributes.h"
#include "adapters/storage/mstick/format.h"
#include "cnor/binary.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"
#include "cnor/types/null.h"

/**
 * @brief Wait for one unambiguous card interrupt state.
 * @param[in] transport Live controller transport.
 * @param[in] expected Required buffer-request or command-end flag.
 * @return true on requested state without a card error.
 */
static cnor_bool_t
wait_card(const cnor_mstick_transport_t *transport, cnor_uint8_t expected)
{
    for (cnor_uint32_t i = 0; i < CNOR_MSTICK_POLL_LIMIT; ++i)
    {
        cnor_uint8_t flags;
        if (!transport->exchange(transport->context, CNOR_MSTICK_TPC_INT, CNOR_NULL, &flags,
                                 sizeof(flags)) ||
            (flags & (CNOR_MSTICK_INT_ERROR | CNOR_MSTICK_INT_REJECT)))
        {
            return CNOR_FALSE;
        }
        cnor_uint8_t state = flags & (CNOR_MSTICK_INT_REQUEST | CNOR_MSTICK_INT_END);
        if (state)
        {
            return state == expected;
        }
    }
    return CNOR_FALSE;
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
static cnor_bool_t
read_units(const cnor_mstick_transport_t *transport, cnor_uint8_t command, cnor_uint32_t first,
           cnor_uint16_t count, cnor_uint8_t *data)
{
    cnor_uint8_t packet[CNOR_MSTICK_COMMAND_BYTES];
    packet[0] = command;
    cnor_binary_write_be16(packet + 1, count);
    cnor_binary_write_be32(packet + 1 + sizeof(count), first);
    if (!transport->exchange(transport->context, CNOR_MSTICK_TPC_EXT_CMD, packet, CNOR_NULL,
                             sizeof(packet)))
    {
        return CNOR_FALSE;
    }
    for (cnor_uint32_t i = 0; i < count; ++i)
    {
        if (!wait_card(transport, CNOR_MSTICK_INT_REQUEST) ||
            !transport->exchange(transport->context, CNOR_MSTICK_TPC_LONG_READ, CNOR_NULL,
                                 data + (cnor_size_t)i * CNOR_MSTICK_SECTOR, CNOR_MSTICK_SECTOR))
        {
            return CNOR_FALSE;
        }
    }
    return wait_card(transport, CNOR_MSTICK_INT_END);
}

/**
 * @brief Read the needed prefix from a system information attribute.
 * @param[in] transport Live card.
 * @param[out] sectors Advertised user sector count.
 * @return true for a validated attribute directory and geometry.
 */
static cnor_bool_t
capacity(const cnor_mstick_transport_t *transport, cnor_uint32_t *sectors)
{
    cnor_uint8_t unit[CNOR_MSTICK_SECTOR];
    cnor_uint8_t info[CNOR_MSTICK_SYSINFO_BYTES];
    cnor_uint32_t offset;
    if (!read_units(transport, CNOR_MSTICK_CMD_ATTRIBUTES, 0, 1, unit) ||
        !cnor_mstick_system_offset(unit, &offset))
    {
        return CNOR_FALSE;
    }
    cnor_uint32_t first = offset / CNOR_MSTICK_SECTOR;
    cnor_uint32_t within = offset % CNOR_MSTICK_SECTOR;
    if (first && !read_units(transport, CNOR_MSTICK_CMD_ATTRIBUTES, first, 1, unit))
    {
        return CNOR_FALSE;
    }
    cnor_size_t done = 0;
    while (done < sizeof(info))
    {
        while (within < CNOR_MSTICK_SECTOR && done < sizeof(info))
        {
            info[done++] = unit[within++];
        }
        if (done < sizeof(info))
        {
            within = 0;
            if (!read_units(transport, CNOR_MSTICK_CMD_ATTRIBUTES, ++first, 1, unit))
            {
                return CNOR_FALSE;
            }
        }
    }
    return cnor_mstick_system_capacity(info, sectors);
}

/**
 * @brief Read validated logical blocks via the card protocol.
 * @param[in,out] context Live card state.
 * @param[in] first First user-data sector.
 * @param[in] count Requested sector count.
 * @param[out] data Writable complete buffer.
 * @return true on full transfer; errors seal the card until power-cycle and initialization.
 */
static cnor_bool_t
read_blocks(void *context, cnor_uint64_t first, cnor_size_t count, cnor_uint8_t *data)
{
    cnor_mstick_pro_t *card = context;
    if (!card || !card->ready || !count || !data || first >= card->block.geometry.count ||
        count > card->block.geometry.count - first || count > CNOR_SIZE_MAX / CNOR_MSTICK_SECTOR)
    {
        return CNOR_FALSE;
    }
    while (count)
    {
        cnor_uint16_t batch =
            (cnor_uint16_t)(count > CNOR_MSTICK_MAX_COUNT ? CNOR_MSTICK_MAX_COUNT : count);
        if (!read_units(card->transport, CNOR_MSTICK_CMD_READ, (cnor_uint32_t)first, batch, data))
        {
            card->ready = CNOR_FALSE;
            return CNOR_FALSE;
        }
        first += batch;
        count -= batch;
        data += (cnor_size_t)batch * CNOR_MSTICK_SECTOR;
    }
    return CNOR_TRUE;
}

cnor_bool_t
cnor_mstick_pro_init(cnor_mstick_pro_t *card, const cnor_mstick_transport_t *transport)
{
    cnor_uint8_t window[CNOR_MSTICK_WINDOW_BYTES] = {CNOR_MSTICK_ID_OFFSET, CNOR_MSTICK_ID_BYTES, 0,
                                                     0};
    cnor_uint8_t id[CNOR_MSTICK_ID_BYTES];
    cnor_uint32_t sectors;
    if (!card || !transport || !transport->exchange)
    {
        return CNOR_FALSE;
    }
    card->ready = CNOR_FALSE;
    if (!wait_card(transport, CNOR_MSTICK_INT_END) ||
        !transport->exchange(transport->context, CNOR_MSTICK_TPC_WINDOW, window, CNOR_NULL,
                             sizeof(window)) ||
        !transport->exchange(transport->context, CNOR_MSTICK_TPC_REG_READ, CNOR_NULL, id,
                             sizeof(id)) ||
        id[0] != CNOR_MSTICK_ID_TYPE || id[CNOR_MSTICK_ID_CATEGORY] || id[CNOR_MSTICK_ID_CLASS] ||
        !capacity(transport, &sectors))
    {
        return CNOR_FALSE;
    }
    card->transport = transport;
    card->block.geometry.bytes = CNOR_MSTICK_SECTOR;
    card->block.geometry.count = sectors;
    card->block.read = read_blocks;
    card->block.write = CNOR_NULL;
    card->block.flush = CNOR_NULL;
    card->block.context = card;
    card->ready = CNOR_TRUE;
    return CNOR_TRUE;
}
