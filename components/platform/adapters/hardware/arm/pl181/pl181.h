/**
 * @file
 * @brief PL181 multimedia card interface as a polled SD host controller.
 */
#ifndef CNOR_ARM_PL181_H
#define CNOR_ARM_PL181_H

#include "cnor/fs/sd/transport.h"
#include "lh/core/addr.h"
#include "lh/core/bool.h"

/**
 * @brief One memory-mapped card interface.
 */
struct cnor_pl181
{
    /**
     * @brief Native register base address.
     */
    lh_uaddr_t base;
    /**
     * @brief Host controller contract for the card protocol.
     */
    cnor_fs_sd_transport_t transport;
};
/**
 * @brief Alias for PL181 state.
 */
typedef struct cnor_pl181 cnor_pl181_t;

/**
 * @brief Power the card slot and start the identification clock.
 * Every wait is a bounded number of register reads; no interrupt is raised.
 * @param[in,out] host Stable state with its base set; its transport refers to it.
 * @return true for valid state; an empty slot shows only in the first answered command.
 */
lh_bool_t
cnor_pl181_init(cnor_pl181_t *host);

#endif /* CNOR_ARM_PL181_H */
