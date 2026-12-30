/**
 * @file
 * @brief Optional read-only FAT16 filesystem over the native block contract.
 */
#ifndef CNOR_FAT16_H
#define CNOR_FAT16_H

#include "adapters/storage/fat16/geometry.h"
#include "adapters/storage/fat16/slot.h"
#include "adapters/storage/fat/fat.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Alias for one shared FAT volume initialized as FAT16.
 */
typedef cnor_fat_t cnor_fat16_t;

/**
 * @brief Validate the boot parameter block and initialize a read-only volume.
 * The caller serializes access and keeps the media immutable until unmount.
 * No slots may be reused by other volumes, and no open file may survive reinitialization.
 * @param[out] volume Fresh stable storage, not currently mounted.
 * @param[in] block Initialized provider kept live until unmount.
 * @param[in] base Byte offset of the volume on the provider.
 * @param[in] length Accessible volume bytes; may include unused trailing space.
 * @param[out] slots Stable caller-owned open-file slots.
 * @param[in] count Number of slots, nonzero and within native cookie range.
 * @param[out] scratch At least one logical block, disjoint from all other buffers and media.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true for supported, in-range FAT16 geometry.
 */
cnor_bool_t
cnor_fat16_init(cnor_fat16_t *volume, const cnor_block_t *block, cnor_uint64_t base,
                cnor_uint64_t length, cnor_fat16_slot_t *slots, cnor_size_t count,
                cnor_uint8_t *scratch, cnor_size_t scratch_size);

#endif /* CNOR_FAT16_H */
