/**
 * @file
 * @brief Native DB2010 FIFO packet transport, card detect and exclusive power lifetime.
 */
#include "adapters/hardware/db2010/mstick/mstick.h"
#include "adapters/hardware/db2010/mstick/register.h"
#include "cnor/fs/mstick/format.h"
#include "cnor/dev.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief Read one native halfword register.
 * @param[in] base Mapped hardware bank.
 * @param[in] offset Register byte offset.
 * @return Register value.
 */
static lh_u16_t
read16(lh_uaddr_t base, lh_uaddr_t offset)
{
    return *(volatile lh_u16_t *)(base + offset);
}

/**
 * @brief Write one native halfword register.
 * @param[in] base Mapped hardware bank.
 * @param[in] offset Register byte offset.
 * @param[in] value Register value.
 */
static void
write16(lh_uaddr_t base, lh_uaddr_t offset, lh_u16_t value)
{
    *(volatile lh_u16_t *)(base + offset) = value;
}

/**
 * @brief Wait for controller status without relying on IRQ routing.
 * @param[in] host Active exclusive controller.
 * @param[in] flag Required packet or card-ready bit.
 * @return true on observed flag without a timeout.
 */
static lh_bool_t
wait_status(const cnor_db2010_mstick_t *host, lh_u16_t flag)
{
    for (lh_u32_t i = 0; i < CNOR_DB2010_MSTICK_POLL_LIMIT; ++i)
    {
        lh_u16_t status = read16(host->base, CNOR_DB2010_MSTICK_STATUS);
        if (status & CNOR_DB2010_MSTICK_TIMEOUT)
        {
            return lh_bool_false;
        }
        if (status & flag)
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Wait for receive FIFO occupancy or a transport timeout.
 * @param[in] host Active exclusive controller.
 * @param[in] count Required FIFO bytes.
 * @return true when the requested width can be consumed.
 */
static lh_bool_t
wait_receive(const cnor_db2010_mstick_t *host, lh_usize_t count)
{
    for (lh_u32_t i = 0; i < CNOR_DB2010_MSTICK_POLL_LIMIT; ++i)
    {
        if (read16(host->base, CNOR_DB2010_MSTICK_STATUS) & CNOR_DB2010_MSTICK_TIMEOUT)
        {
            return lh_bool_false;
        }
        if ((read16(host->base, CNOR_DB2010_MSTICK_FILL) & CNOR_DB2010_MSTICK_RX_FILL_MASK) >=
            count)
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Check the active-low insertion contact.
 * @param[in] host Exclusive controller with detect direction set to input.
 * @return true while the card contact reports inserted.
 */
static lh_bool_t
present(const cnor_db2010_mstick_t *host)
{
    return !(read16(host->gpio, CNOR_DB2010_MSTICK_DETECT) & CNOR_DB2010_MSTICK_DETECT_BIT);
}

/**
 * @brief Transfer a supported read-only card TPC packet through the controller FIFO.
 * @param[in,out] context Active host state.
 * @param[in] tpc Supported transport protocol command.
 * @param[in] tx Write payload for read-only protocol setup, otherwise null.
 * @param[out] rx Packet receive buffer, otherwise null.
 * @param[in] bytes Packet length.
 * @return true on complete hardware packet transfer.
 */
static lh_bool_t
exchange(void *context, lh_u8_t tpc, const lh_u8_t *tx, lh_u8_t *rx, lh_usize_t bytes)
{
    cnor_db2010_mstick_t *host = context;
    lh_bool_t write = tpc == CNOR_FS_MSTICK_TPC_WINDOW || tpc == CNOR_FS_MSTICK_TPC_EXT_CMD;
    lh_bool_t word = tpc == CNOR_FS_MSTICK_TPC_LONG_READ;
    if (!host || !host->active || !present(host) || (write && (!tx || rx)) ||
        (!write && (!rx || tx)))
    {
        return lh_bool_false;
    }
    if ((tpc == CNOR_FS_MSTICK_TPC_WINDOW && bytes != CNOR_FS_MSTICK_WINDOW_BYTES) ||
        (tpc == CNOR_FS_MSTICK_TPC_EXT_CMD &&
         (bytes != CNOR_FS_MSTICK_COMMAND_BYTES ||
          (tx[0] != CNOR_FS_MSTICK_CMD_READ && tx[0] != CNOR_FS_MSTICK_CMD_ATTRIBUTES))) ||
        (tpc == CNOR_FS_MSTICK_TPC_REG_READ && bytes != CNOR_FS_MSTICK_ID_BYTES) ||
        (tpc == CNOR_FS_MSTICK_TPC_INT && bytes != 1u) ||
        (word && bytes != CNOR_FS_MSTICK_SECTOR) ||
        (!write && !word && tpc != CNOR_FS_MSTICK_TPC_REG_READ && tpc != CNOR_FS_MSTICK_TPC_INT))
    {
        return lh_bool_false;
    }
    lh_uaddr_t base = host->base;
    write16(base, CNOR_DB2010_MSTICK_STATUS,
            CNOR_DB2010_MSTICK_DONE | CNOR_DB2010_MSTICK_TIMEOUT | CNOR_DB2010_MSTICK_CARD_INT);
    write16(base, CNOR_DB2010_MSTICK_FIFO_WIDTH, word ? CNOR_DB2010_MSTICK_RX_WORD : 0);
    write16(base, CNOR_DB2010_MSTICK_COMMAND,
            (lh_u16_t)(((lh_u16_t)tpc << CNOR_DB2010_MSTICK_TPC_SHIFT) | bytes));
    if (write)
    {
        for (lh_usize_t i = 0; i < bytes; ++i)
        {
            *(volatile lh_u8_t *)(base + CNOR_DB2010_MSTICK_TX) = tx[i];
        }
    }
    else if (word)
    {
        for (lh_usize_t i = 0; i < bytes; i += CNOR_DB2010_MSTICK_WORD_BYTES)
        {
            if (!wait_receive(host, CNOR_DB2010_MSTICK_WORD_BYTES))
            {
                return lh_bool_false;
            }
            lh_u32_t value = *(volatile lh_u32_t *)(base + CNOR_DB2010_MSTICK_RX);
            for (lh_usize_t j = 0; j < CNOR_DB2010_MSTICK_WORD_BYTES; ++j)
            {
                rx[i + j] = (lh_u8_t)(value >> (j * CNOR_FS_MSTICK_BYTE_SHIFT));
            }
        }
    }
    else
    {
        for (lh_usize_t i = 0; i < bytes; ++i)
        {
            if (!wait_receive(host, 1u))
            {
                return lh_bool_false;
            }
            rx[i] = *(volatile lh_u8_t *)(base + CNOR_DB2010_MSTICK_RX);
        }
    }
    if (!wait_status(host, CNOR_DB2010_MSTICK_DONE))
    {
        return lh_bool_false;
    }
    write16(base, CNOR_DB2010_MSTICK_STATUS, CNOR_DB2010_MSTICK_DONE);
    return present(host);
}

/**
 * @brief Restore one owned GPIO bit without overwriting neighboring state.
 * @param[in] gpio Mapped GPIO bank.
 * @param[in] offset Register byte offset.
 * @param[in] mask Owned bit mask.
 * @param[in] saved Original register value.
 */
static void
restore_bit(lh_uaddr_t gpio, lh_uaddr_t offset, lh_u16_t mask, lh_u16_t saved)
{
    lh_u16_t current = read16(gpio, offset);
    write16(gpio, offset, (lh_u16_t)((current & ~mask) | (saved & mask)));
}

/**
 * @brief Return only the owned GPIO changes and quiesce the transport.
 * @param[in,out] host Exclusive host with saved GPIO state.
 */
static void
power_off(cnor_db2010_mstick_t *host)
{
    write16(host->base, CNOR_DB2010_MSTICK_IRQ_CONTROL, 0);
    write16(host->base, CNOR_DB2010_MSTICK_STATUS,
            CNOR_DB2010_MSTICK_DONE | CNOR_DB2010_MSTICK_TIMEOUT | CNOR_DB2010_MSTICK_CARD_INT);
    restore_bit(host->gpio, CNOR_DB2010_MSTICK_POWER, CNOR_DB2010_MSTICK_POWER_BIT, host->power);
    restore_bit(host->gpio, CNOR_DB2010_MSTICK_DIRECTION, CNOR_DB2010_MSTICK_DETECT_BIT,
                host->direction);
    host->card.ready = lh_bool_false;
    host->active = lh_bool_false;
}

/**
 * @brief Bind a controller described by trusted GPIO and register resources.
 * @param[in,out] context Fresh inactive controller.
 * @param[in] device Validated compatible device descriptor.
 * @return true only after successful native card detect, power and capacity discovery.
 */
static lh_bool_t
probe(void *context, const cnor_dev_t *device)
{
    cnor_db2010_mstick_t *host = context;
    const cnor_dev_resource_t *reg =
        cnor_dev_find_resource(device, CNOR_DEV_RESOURCE_MMIO, "registers");
    const cnor_dev_resource_t *gpio =
        cnor_dev_find_resource(device, CNOR_DEV_RESOURCE_MMIO, "gpio");
    if (!host || host->active || !reg || !gpio ||
        reg->value.range.base != CNOR_DB2010_MSTICK_BASE ||
        reg->value.range.size < CNOR_DB2010_MSTICK_EXTENT ||
        gpio->value.range.base != CNOR_DB2010_MSTICK_GPIO_BASE ||
        gpio->value.range.size < CNOR_DB2010_MSTICK_GPIO_EXTENT)
    {
        return lh_bool_false;
    }
    host->base = (lh_uaddr_t)reg->value.range.base;
    host->gpio = (lh_uaddr_t)gpio->value.range.base;
    host->power = read16(host->gpio, CNOR_DB2010_MSTICK_POWER);
    host->direction = read16(host->gpio, CNOR_DB2010_MSTICK_DIRECTION);
    if (host->power & CNOR_DB2010_MSTICK_POWER_BIT)
    {
        return lh_bool_false;
    }
    write16(host->gpio, CNOR_DB2010_MSTICK_DIRECTION,
            (lh_u16_t)(host->direction & ~CNOR_DB2010_MSTICK_DETECT_BIT));
    if (!present(host))
    {
        restore_bit(host->gpio, CNOR_DB2010_MSTICK_DIRECTION, CNOR_DB2010_MSTICK_DETECT_BIT,
                    host->direction);
        return lh_bool_false;
    }
    write16(host->base, CNOR_DB2010_MSTICK_IRQ_CONTROL, 0);
    write16(host->base, CNOR_DB2010_MSTICK_STATUS,
            CNOR_DB2010_MSTICK_DONE | CNOR_DB2010_MSTICK_TIMEOUT | CNOR_DB2010_MSTICK_CARD_INT);
    write16(host->gpio, CNOR_DB2010_MSTICK_POWER,
            (lh_u16_t)(host->power | CNOR_DB2010_MSTICK_POWER_BIT));
    host->active = lh_bool_true;
    host->transport.exchange = exchange;
    host->transport.context = host;
    if (!wait_status(host, CNOR_DB2010_MSTICK_CARD_INT) ||
        !cnor_fs_mstick_pro_init(&host->card, &host->transport))
    {
        power_off(host);
        return lh_bool_false;
    }
    return lh_bool_true;
}

/**
 * @brief Unbind after all block consumers and mounts have been released.
 * @param[in,out] context Active controller.
 * @return true once card power and GPIO state are restored.
 */
static lh_bool_t
remove_host(void *context)
{
    cnor_db2010_mstick_t *host = context;
    if (!host || !host->active)
    {
        return lh_bool_false;
    }
    power_off(host);
    return lh_bool_true;
}

const cnor_dev_driver_t cnor_db2010_mstick_driver = {"cnor,db2010-w810-mstick", probe, remove_host};
