/**
 * @file
 * @brief First ATA disk of the primary channel as a polled block device.
 */
#ifndef CNOR_X86_ATA_H
#define CNOR_X86_ATA_H

#include "cnor/fs/block.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Caller-owned serialized disk state.
 */
struct cnor_x86_ata
{
    /**
     * @brief First port of the channel.
     */
    lh_u16_t base;
    /**
     * @brief Control port of the channel.
     */
    lh_u16_t control;
    /**
     * @brief Block interface with 512-byte sectors.
     */
    cnor_fs_block_t block;
};
/**
 * @brief Alias for one ATA disk.
 */
typedef struct cnor_x86_ata cnor_x86_ata_t;

/**
 * @brief Find the first disk of a channel and read its capacity.
 * Transfers are polled and hold the caller until the disk has answered, at most for
 * a bounded number of status reads. The disk may keep written sectors in its own
 * cache until a flush. Only the first 128 GiB of a larger disk are visible.
 * @param[in,out] disk Stable state with both ports set; its block interface refers to it.
 * @return true for a present disk with linear sector numbers and 512-byte sectors.
 */
lh_bool_t
cnor_x86_ata_init(cnor_x86_ata_t *disk);

#endif /* CNOR_X86_ATA_H */
