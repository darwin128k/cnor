/**
 * @file
 * @brief SD card identification and single-block transfers.
 */
#include "cnor/fs/sd/card.h"
#include "cnor/fs/sd/format.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Send a command that the card answers with its status.
 * @param[in] card Card with a transport.
 * @param[in] index Command number.
 * @param[in] argument Command argument.
 * @param[out] status Card status.
 * @return true if the card answered without an error.
 */
static lh_bool_t
command(const cnor_fs_sd_card_t *card, lh_u8_t index, lh_u32_t argument, lh_u32_t *status)
{
    const cnor_fs_sd_transport_t *bus = card->transport;
    return bus->command(bus->context, index, argument, CNOR_FS_SD_RESPONSE_SHORT, status) &&
           !(*status & CNOR_FS_SD_STATUS_ERRORS);
}

/**
 * @brief Wait until the card has stored everything and can take a command.
 * @param[in] card Selected card.
 * @return true once it is ready; false after an error or a timeout.
 */
static lh_bool_t
settled(const cnor_fs_sd_card_t *card)
{
    for (lh_u32_t i = 0; i < CNOR_FS_SD_STORE_ATTEMPTS; ++i)
    {
        lh_u32_t status;
        if (!command(card, CNOR_FS_SD_STATUS, card->address, &status))
        {
            return lh_bool_false;
        }
        if ((status & CNOR_FS_SD_STATUS_READY) &&
            ((status >> CNOR_FS_SD_STATUS_STATE_SHIFT) & CNOR_FS_SD_STATUS_STATE_MASK) ==
                CNOR_FS_SD_STATE_TRANSFER)
        {
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Express a block number as the card counts.
 * @param[in] card Selected card.
 * @param[in] block Block number within the capacity.
 * @return Command argument.
 */
static lh_u32_t
position(const cnor_fs_sd_card_t *card, lh_u64_t block)
{
    return card->blocks ? (lh_u32_t)block : (lh_u32_t)block << CNOR_FS_SD_BLOCK_SHIFT;
}

/**
 * @brief Read blocks one by one.
 * @param[in,out] context Selected card.
 * @param[in] first First block within the capacity.
 * @param[in] count Number of blocks.
 * @param[out] data Writable output.
 * @return true after all blocks.
 */
static lh_bool_t
read_blocks(void *context, lh_u64_t first, lh_usize_t count, lh_u8_t *data)
{
    const cnor_fs_sd_card_t *card = context;
    const cnor_fs_sd_transport_t *bus = card->transport;
    for (lh_usize_t i = 0; i < count; ++i)
    {
        lh_u32_t status;
        if (!bus->receive(bus->context, CNOR_FS_SD_READ, position(card, first + i),
                          data + i * CNOR_FS_SD_BLOCK_BYTES, &status) ||
            (status & CNOR_FS_SD_STATUS_ERRORS))
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

/**
 * @brief Write blocks one by one and wait until each is stored.
 * @param[in,out] context Selected card.
 * @param[in] first First block within the capacity.
 * @param[in] count Number of blocks.
 * @param[in] data Readable source.
 * @return true after all blocks.
 */
static lh_bool_t
write_blocks(void *context, lh_u64_t first, lh_usize_t count, const lh_u8_t *data)
{
    const cnor_fs_sd_card_t *card = context;
    const cnor_fs_sd_transport_t *bus = card->transport;
    for (lh_usize_t i = 0; i < count; ++i)
    {
        lh_u32_t status;
        if (!bus->send(bus->context, CNOR_FS_SD_WRITE, position(card, first + i),
                       data + i * CNOR_FS_SD_BLOCK_BYTES, &status) ||
            (status & CNOR_FS_SD_STATUS_ERRORS) || !settled(card))
        {
            return lh_bool_false;
        }
    }
    return lh_bool_true;
}

/**
 * @brief Confirm that nothing is left to store.
 * @param[in,out] context Selected card.
 * @return true for an idle card without an error.
 */
static lh_bool_t
flush(void *context)
{
    return settled(context);
}

/**
 * @brief Start the card and find out how it counts.
 * @param[in,out] card Card with a transport.
 * @return true once the card has finished its start.
 */
static lh_bool_t
start(cnor_fs_sd_card_t *card)
{
    const cnor_fs_sd_transport_t *bus = card->transport;
    lh_u32_t answer;
    lh_u32_t offer = CNOR_FS_SD_VOLTAGES;
    if (!bus->command(bus->context, CNOR_FS_SD_RESET, 0u, CNOR_FS_SD_RESPONSE_NONE, lh_null))
    {
        return lh_bool_false;
    }
    if (bus->command(bus->context, CNOR_FS_SD_CONDITION, CNOR_FS_SD_CONDITION_PATTERN,
                     CNOR_FS_SD_RESPONSE_SHORT, &answer))
    {
        if ((answer & CNOR_FS_SD_CONDITION_MASK) != CNOR_FS_SD_CONDITION_PATTERN)
        {
            return lh_bool_false;
        }
        offer |= CNOR_FS_SD_HIGH_CAPACITY;
    }
    for (lh_u32_t i = 0; i < CNOR_FS_SD_POWER_ATTEMPTS; ++i)
    {
        /* An old card still reports the unknown voltage check here, so ignore the status. */
        if (!bus->command(bus->context, CNOR_FS_SD_APPLICATION, 0u, CNOR_FS_SD_RESPONSE_SHORT,
                          &answer) ||
            !bus->command(bus->context, CNOR_FS_SD_OPERATE, offer, CNOR_FS_SD_RESPONSE_OPEN,
                          &answer))
        {
            return lh_bool_false;
        }
        if (answer & CNOR_FS_SD_POWERED)
        {
            card->blocks = (answer & CNOR_FS_SD_HIGH_CAPACITY) != 0;
            return lh_bool_true;
        }
    }
    return lh_bool_false;
}

/**
 * @brief Decode the capacity.
 * @param[in] words Card-specific data, the most significant word first.
 * @return Number of 512-byte blocks, zero for an unsupported layout.
 */
static lh_u64_t
capacity(const lh_u32_t *words)
{
    lh_u32_t size;
    switch (words[0] >> CNOR_FS_SD_CSD_VERSION_SHIFT)
    {
    case 0:
    {
        lh_u32_t length = (words[1] >> CNOR_FS_SD_CSD_LENGTH_SHIFT) & CNOR_FS_SD_CSD_LENGTH_MASK;
        lh_u32_t factor = (words[2] >> CNOR_FS_SD_CSD_FACTOR_SHIFT) & CNOR_FS_SD_CSD_FACTOR_MASK;
        if (length < CNOR_FS_SD_BLOCK_SHIFT || length > CNOR_FS_SD_CSD_LENGTH_MAX)
        {
            return 0;
        }
        size = ((words[1] & CNOR_FS_SD_CSD_SIZE_HIGH_MASK) << CNOR_FS_SD_CSD_SIZE_HIGH_SHIFT) |
               (words[2] >> CNOR_FS_SD_CSD_SIZE_LOW_SHIFT);
        return (lh_u64_t)(size + 1u)
               << (factor + CNOR_FS_SD_CSD_FACTOR_BIAS + length - CNOR_FS_SD_BLOCK_SHIFT);
    }
    case 1:
        size = ((words[1] & CNOR_FS_SD_CSD_WIDE_HIGH_MASK) << CNOR_FS_SD_CSD_WIDE_HIGH_SHIFT) |
               (words[2] >> CNOR_FS_SD_CSD_WIDE_HIGH_SHIFT);
        return (lh_u64_t)(size + 1u) << CNOR_FS_SD_CSD_WIDE_UNIT_SHIFT;
    default:
        return 0;
    }
}

lh_bool_t
cnor_fs_sd_card_init(cnor_fs_sd_card_t *card, const cnor_fs_sd_transport_t *transport)
{
    lh_u32_t words[CNOR_FS_SD_LONG_WORDS];
    lh_u32_t answer;
    if (!card || !transport || !transport->command || !transport->receive || !transport->send ||
        !transport->accelerate)
    {
        return lh_bool_false;
    }
    card->transport = transport;
    card->address = 0;
    if (!start(card) ||
        !transport->command(transport->context, CNOR_FS_SD_IDENTIFY, 0u, CNOR_FS_SD_RESPONSE_LONG,
                            words) ||
        !transport->command(transport->context, CNOR_FS_SD_ADDRESS, 0u, CNOR_FS_SD_RESPONSE_SHORT,
                            &answer))
    {
        return lh_bool_false;
    }
    card->address = answer & CNOR_FS_SD_ADDRESS_MASK;
    if (!card->address || !transport->command(transport->context, CNOR_FS_SD_CAPACITY,
                                              card->address, CNOR_FS_SD_RESPONSE_LONG, words))
    {
        return lh_bool_false;
    }
    card->block.geometry.bytes = CNOR_FS_SD_BLOCK_BYTES;
    card->block.geometry.count = capacity(words);
    card->block.read = read_blocks;
    card->block.write = write_blocks;
    card->block.flush = flush;
    card->block.context = card;
    if (!card->block.geometry.count || !command(card, CNOR_FS_SD_SELECT, card->address, &answer))
    {
        return lh_bool_false;
    }
    transport->accelerate(transport->context);
    return command(card, CNOR_FS_SD_LENGTH, CNOR_FS_SD_BLOCK_BYTES, &answer) && settled(card);
}
