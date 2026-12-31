/**
 * @file
 * @brief Optional FAT lookup and read mechanism over the native block contract.
 */
#ifndef CNOR_FS_FAT_H
#define CNOR_FS_FAT_H

#include "cnor/fs/fat/geometry.h"
#include "cnor/fs/fat/kind.h"
#include "cnor/fs/fat/slot.h"
#include "cnor/fs/block.h"
#include "cnor/fs.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief Serialized volume backed by a FAT partition or image.
 * No global state, allocation, partition parsing or hosted library is required.
 */
struct cnor_fs_fat
{
    /**
     * @brief Borrowed readable block provider.
     */
    const cnor_fs_block_t *block;
    /**
     * @brief Byte offset of the partition on the block provider.
     */
    lh_uint64_t base;
    /**
     * @brief Validated volume length in bytes.
     */
    lh_uint64_t length;
    /**
     * @brief Checked FAT layout.
     */
    cnor_fs_fat_geometry_t geometry;
    /**
     * @brief Selected validated on-disk FAT variant.
     */
    cnor_fs_fat_kind_t kind;
    /**
     * @brief Stable caller-owned open-file slots.
     */
    cnor_fs_fat_slot_t *slots;
    /**
     * @brief Number of accessible slots.
     */
    lh_size_t count;
    /**
     * @brief Disjoint logical-block transfer scratch.
     */
    lh_uint8_t *scratch;
    /**
     * @brief Accessible scratch size in bytes.
     */
    lh_size_t scratch_size;
    /**
     * @brief Native provider to mount through VFS.
     */
    cnor_fs_t fs;
};
/**
 * @brief Alias for an independent FAT volume.
 */
typedef struct cnor_fs_fat cnor_fs_fat_t;

/**
 * @brief Validate the boot parameter block and initialize a read-only volume.
 * The caller serializes access and keeps the media immutable until unmount.
 * No slots may be reused by other volumes, and no open file may survive reinitialization.
 * @param[out] volume Fresh stable storage, not currently mounted.
 * @param[in] kind Required on-disk FAT variant.
 * @param[in] block Initialized provider kept live until unmount.
 * @param[in] base Byte offset of the volume on the provider.
 * @param[in] length Accessible volume bytes; may include unused trailing space.
 * @param[out] slots Stable caller-owned open-file slots.
 * @param[in] count Number of slots, nonzero and within native cookie range.
 * @param[out] scratch At least one logical block, disjoint from all other buffers and media.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true for supported, in-range FAT geometry.
 */
lh_bool_t
cnor_fs_fat_init(cnor_fs_fat_t *volume, cnor_fs_fat_kind_t kind, const cnor_fs_block_t *block,
                 lh_uint64_t base, lh_uint64_t length, cnor_fs_fat_slot_t *slots, lh_size_t count,
                 lh_uint8_t *scratch, lh_size_t scratch_size);
/**
 * @brief Resolve a live native cookie to its stable open slot.
 * @param[in,out] volume Live serialized volume.
 * @param[in] cookie Native slot index plus one.
 * @return Borrowed open slot or null.
 */
cnor_fs_fat_slot_t *
cnor_fs_fat_open_slot(cnor_fs_fat_t *volume, lh_uint32_t cookie);

#endif /* CNOR_FS_FAT_H */
