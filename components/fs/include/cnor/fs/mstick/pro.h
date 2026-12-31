/**
 * @file
 * @brief Read-only Memory Stick PRO storage over a replaceable TPC transport.
 */
#ifndef CNOR_FS_MSTICK_PRO_H
#define CNOR_FS_MSTICK_PRO_H

#include "cnor/fs/mstick/transport.h"
#include "cnor/fs/block.h"
#include "lh/core/bool.h"

/**
 * @brief Caller-owned serialized card state.
 * Failed transport or card responses seal reads until reinitialization after a power cycle.
 */
struct cnor_fs_mstick_pro
{
    /**
     * @brief Borrowed powered transport, kept live while the card is bound.
     */
    const cnor_fs_mstick_transport_t *transport;
    /**
     * @brief Block interface, with no writer or flush callback.
     */
    cnor_fs_block_t block;
    /**
     * @brief True only while initialized and no transfer failure has occurred.
     */
    lh_bool_t ready;
};
/**
 * @brief Alias for one Memory Stick PRO storage instance.
 */
typedef struct cnor_fs_mstick_pro cnor_fs_mstick_pro_t;

/**
 * @brief Identify a powered PRO storage card and read its advertised capacity.
 * The supported subset uses 512-byte user data units. No write commands are issued.
 * @param[out] card Fresh stable state, not currently mounted.
 * @param[in] transport Already powered, responsive, exclusive packet provider.
 * @return true when card identification, attributes and capacity are valid.
 */
lh_bool_t
cnor_fs_mstick_pro_init(cnor_fs_mstick_pro_t *card, const cnor_fs_mstick_transport_t *transport);

#endif /* CNOR_FS_MSTICK_PRO_H */
