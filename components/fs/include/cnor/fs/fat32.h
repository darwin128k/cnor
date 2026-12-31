/**
 * @file
 * @brief Optional read-only FAT32 filesystem over the native block contract.
 */
#ifndef CNOR_FS_FAT32_H
#define CNOR_FS_FAT32_H

#include "cnor/fs/fat32/geometry.h"
#include "cnor/fs/fat32/slot.h"
#include "cnor/fs/fat.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Alias for one shared FAT volume initialized as FAT32.
 */
typedef cnor_fs_fat_t cnor_fs_fat32_t;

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
 * @return true for supported, in-range FAT32 geometry.
 */
lh_bool_t
cnor_fs_fat32_init(cnor_fs_fat32_t *volume, const cnor_fs_block_t *block, lh_u64_t base,
                   lh_u64_t length, cnor_fs_fat32_slot_t *slots, lh_usize_t count, lh_u8_t *scratch,
                   lh_usize_t scratch_size);

#endif /* CNOR_FS_FAT32_H */
