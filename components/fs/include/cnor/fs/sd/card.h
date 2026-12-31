/**
 * @file
 * @brief SD memory card as a block device over a replaceable host controller.
 */
#ifndef CNOR_FS_SD_CARD_H
#define CNOR_FS_SD_CARD_H

#include "cnor/fs/sd/transport.h"
#include "cnor/fs/block.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Caller-owned serialized card state.
 */
struct cnor_fs_sd_card
{
    /**
     * @brief Borrowed host controller, kept live while the card is used.
     */
    const cnor_fs_sd_transport_t *transport;
    /**
     * @brief Block interface with 512-byte blocks.
     */
    cnor_fs_block_t block;
    /**
     * @brief Bus address that the card chose, in the upper half.
     */
    lh_u32_t address;
    /**
     * @brief Whether the card counts in blocks and not in bytes.
     */
    lh_bool_t blocks;
};
/**
 * @brief Alias for one SD memory card.
 */
typedef struct cnor_fs_sd_card cnor_fs_sd_card_t;

/**
 * @brief Identify a powered card, select it and read its capacity.
 * Cards of standard, high and extended capacity are supported. A write returns only
 * after the card has stored the block, so a flush has nothing left to do but ask.
 * @param[out] card Fresh stable state, not mounted; its block interface refers to it.
 * @param[in] transport Powered exclusive host controller with the identification clock.
 * @return true for a ready card; false if the slot is empty or the card unsupported.
 */
lh_bool_t
cnor_fs_sd_card_init(cnor_fs_sd_card_t *card, const cnor_fs_sd_transport_t *transport);

#endif /* CNOR_FS_SD_CARD_H */
