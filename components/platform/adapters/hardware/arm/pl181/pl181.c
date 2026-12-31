/**
 * @file
 * @brief Polled PL181 commands and single-block transfers.
 */
#include "adapters/hardware/arm/pl181/pl181.h"
#include "adapters/hardware/arm/pl181/register.h"
#include "adapters/hardware/mmio.h"
#include "lh/core/bit/endian.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief Wait for one of several status bits.
 * @param[in] host Initialized host.
 * @param[in] bits Bits to wait for.
 * @return Complete status, zero after the bounded number of reads.
 */
static lh_u32_t
wait(const cnor_pl181_t *host, lh_u32_t bits)
{
    for (lh_u32_t i = 0; i < CNOR_PL181_POLL_LIMIT; ++i)
    {
        lh_u32_t status = cnor_mmio_read32(host->base + CNOR_PL181_STATUS);
        if (status & bits)
        {
            return status;
        }
    }
    return 0;
}

/**
 * @brief Read registers until the supply or the clock has settled.
 * @param[in] host Host with its base set.
 */
static void
settle(const cnor_pl181_t *host)
{
    for (lh_u32_t i = 0; i < CNOR_PL181_SETTLE_READS; ++i)
    {
        (void)cnor_mmio_read32(host->base + CNOR_PL181_STATUS);
    }
}

/**
 * @brief Send one command and collect its answer.
 * @param[in,out] context Initialized host.
 * @param[in] index Command number.
 * @param[in] argument Command argument.
 * @param[in] kind Form of the answer.
 * @param[out] response One word, four words for a long answer, or NULL for none.
 * @return true if the expected answer arrived.
 */
static lh_bool_t
command(void *context, lh_u8_t index, lh_u32_t argument, cnor_fs_sd_response_t kind,
        lh_u32_t *response)
{
    const cnor_pl181_t *host = context;
    lh_u32_t value = index | CNOR_PL181_COMMAND_ENABLE;
    lh_u32_t expected = CNOR_PL181_STATUS_SENT;
    if (kind != CNOR_FS_SD_RESPONSE_NONE)
    {
        value |= CNOR_PL181_COMMAND_RESPONSE;
        expected = CNOR_PL181_STATUS_ANSWERED;
        if (kind == CNOR_FS_SD_RESPONSE_OPEN)
        {
            expected |= CNOR_PL181_STATUS_CHECKSUM;
        }
    }
    if (kind == CNOR_FS_SD_RESPONSE_LONG)
    {
        value |= CNOR_PL181_COMMAND_LONG;
    }
    cnor_mmio_write32(host->base + CNOR_PL181_COMMAND, 0u);
    cnor_mmio_write32(host->base + CNOR_PL181_CLEAR, CNOR_PL181_CLEAR_ALL);
    cnor_mmio_write32(host->base + CNOR_PL181_ARGUMENT, argument);
    cnor_mmio_write32(host->base + CNOR_PL181_COMMAND, value);
    lh_u32_t status = wait(host, expected | CNOR_PL181_STATUS_CHECKSUM | CNOR_PL181_STATUS_TIMEOUT);
    if (!(status & expected))
    {
        return lh_bool_false;
    }
    lh_u32_t words = kind == CNOR_FS_SD_RESPONSE_NONE   ? 0u
                     : kind == CNOR_FS_SD_RESPONSE_LONG ? CNOR_PL181_RESPONSE_WORDS
                                                        : 1u;
    for (lh_u32_t i = 0; i < words; ++i)
    {
        response[i] =
            cnor_mmio_read32(host->base + CNOR_PL181_RESPONSE + (lh_uaddr_t)i * CNOR_PL181_WORD);
    }
    return lh_bool_true;
}

/**
 * @brief Describe the next data block to the controller.
 * @param[in] host Initialized host.
 */
static void
prepare(const cnor_pl181_t *host)
{
    cnor_mmio_write32(host->base + CNOR_PL181_CLEAR, CNOR_PL181_CLEAR_ALL);
    cnor_mmio_write32(host->base + CNOR_PL181_TIMEOUT, CNOR_PL181_TIMEOUT_MAX);
    cnor_mmio_write32(host->base + CNOR_PL181_LENGTH, CNOR_PL181_BLOCK_BYTES);
}

/**
 * @brief Wait for the end of a data block and stop the data path.
 * @param[in] host Initialized host.
 * @param[in] moved Whether every word went through the queue.
 * @return true if the block was transferred without an error.
 */
static lh_bool_t
finish(const cnor_pl181_t *host, lh_bool_t moved)
{
    lh_u32_t status =
        moved ? wait(host, CNOR_PL181_STATUS_DATA_END | CNOR_PL181_STATUS_DATA_ERRORS) : 0u;
    cnor_mmio_write32(host->base + CNOR_PL181_CONTROL, 0u);
    return (status & CNOR_PL181_STATUS_DATA_END) && !(status & CNOR_PL181_STATUS_DATA_ERRORS);
}

/**
 * @brief Receive one block.
 * @param[in,out] context Initialized host.
 * @param[in] index Command number.
 * @param[in] argument Command argument.
 * @param[out] data Writable block.
 * @param[out] response Short answer.
 * @return true after a complete valid block.
 */
static lh_bool_t
receive(void *context, lh_u8_t index, lh_u32_t argument, lh_u8_t *data, lh_u32_t *response)
{
    const cnor_pl181_t *host = context;
    prepare(host);
    /* The data path listens before the command, because the card may answer at once. */
    cnor_mmio_write32(host->base + CNOR_PL181_CONTROL, CNOR_PL181_CONTROL_RECEIVE);
    lh_bool_t ok = command(context, index, argument, CNOR_FS_SD_RESPONSE_SHORT, response);
    for (lh_u32_t i = 0; ok && i < CNOR_PL181_BLOCK_BYTES; i += CNOR_PL181_WORD)
    {
        lh_u32_t status = wait(host, CNOR_PL181_STATUS_RECEIVED | CNOR_PL181_STATUS_DATA_ERRORS);
        ok = (status & CNOR_PL181_STATUS_RECEIVED) && !(status & CNOR_PL181_STATUS_DATA_ERRORS);
        if (ok)
        {
            lh_bit_pack_le32(cnor_mmio_read32(host->base + CNOR_PL181_FIFO), data + i);
        }
    }
    return finish(host, ok);
}

/**
 * @brief Send one block.
 * @param[in,out] context Initialized host.
 * @param[in] index Command number.
 * @param[in] argument Command argument.
 * @param[in] data Readable block.
 * @param[out] response Short answer.
 * @return true once the card has accepted the block.
 */
static lh_bool_t
send(void *context, lh_u8_t index, lh_u32_t argument, const lh_u8_t *data, lh_u32_t *response)
{
    const cnor_pl181_t *host = context;
    if (!command(context, index, argument, CNOR_FS_SD_RESPONSE_SHORT, response))
    {
        return lh_bool_false;
    }
    prepare(host);
    cnor_mmio_write32(host->base + CNOR_PL181_CONTROL, CNOR_PL181_CONTROL_SEND);
    lh_bool_t ok = lh_bool_true;
    lh_u32_t polls = CNOR_PL181_POLL_LIMIT;
    for (lh_u32_t i = 0; ok && i < CNOR_PL181_BLOCK_BYTES;)
    {
        lh_u32_t status = cnor_mmio_read32(host->base + CNOR_PL181_STATUS);
        ok = !(status & CNOR_PL181_STATUS_DATA_ERRORS) && --polls;
        if (ok && !(status & CNOR_PL181_STATUS_SEND_FULL))
        {
            cnor_mmio_write32(host->base + CNOR_PL181_FIFO, lh_bit_unpack_le32(data + i));
            i += CNOR_PL181_WORD;
        }
    }
    return finish(host, ok);
}

/**
 * @brief Raise the clock after the identification.
 * @param[in,out] context Initialized host.
 */
static void
accelerate(void *context)
{
    const cnor_pl181_t *host = context;
    cnor_mmio_write32(host->base + CNOR_PL181_CLOCK,
                      CNOR_PL181_CLOCK_ENABLE | CNOR_PL181_CLOCK_TRANSFER);
    settle(host);
}

lh_bool_t
cnor_pl181_init(cnor_pl181_t *host)
{
    if (!host || !host->base)
    {
        return lh_bool_false;
    }
    cnor_mmio_write32(host->base + CNOR_PL181_MASK_FIRST, 0u);
    cnor_mmio_write32(host->base + CNOR_PL181_MASK_SECOND, 0u);
    cnor_mmio_write32(host->base + CNOR_PL181_CONTROL, 0u);
    cnor_mmio_write32(host->base + CNOR_PL181_POWER, CNOR_PL181_POWER_UP);
    settle(host);
    cnor_mmio_write32(host->base + CNOR_PL181_POWER, CNOR_PL181_POWER_ON);
    cnor_mmio_write32(host->base + CNOR_PL181_CLOCK,
                      CNOR_PL181_CLOCK_ENABLE | CNOR_PL181_CLOCK_IDENTIFY);
    settle(host);
    host->transport.command = command;
    host->transport.receive = receive;
    host->transport.send = send;
    host->transport.accelerate = accelerate;
    host->transport.context = host;
    return lh_bool_true;
}
