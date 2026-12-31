/**
 * @file
 * @brief Optional read-only ext2 filesystem over the native block contract.
 */
#ifndef CNOR_FS_EXT2_H
#define CNOR_FS_EXT2_H

#include "cnor/fs/ext2/reader.h"
#include "cnor/fs/ext2/superblock.h"
#include "cnor/fs/block.h"
#include "cnor/fs.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief One stable open-file slot of an ext2 volume.
 */
struct cnor_fs_ext2_slot
{
    /**
     * @brief Inode number of the open object.
     */
    lh_uint32_t inode;
    /**
     * @brief Length of the open object in bytes.
     */
    lh_uint64_t size;
    /**
     * @brief Whether the slot holds an open object.
     */
    lh_bool_t open;
};
/**
 * @brief Alias for one open-file slot.
 */
typedef struct cnor_fs_ext2_slot cnor_fs_ext2_slot_t;

/**
 * @brief Serialized volume backed by an ext2 partition or image.
 * No global state, allocation or hosted library is required.
 */
struct cnor_fs_ext2
{
    /**
     * @brief Borrowed readable block provider.
     */
    const cnor_fs_block_t *block;
    /**
     * @brief Byte offset of the filesystem on the block provider.
     */
    lh_uint64_t base;
    /**
     * @brief Accessible volume length in bytes.
     */
    lh_uint64_t length;
    /**
     * @brief Disjoint logical-block transfer scratch.
     */
    lh_uint8_t *scratch;
    /**
     * @brief Accessible scratch size in bytes.
     */
    lh_size_t scratch_size;
    /**
     * @brief Bounded view used by the filesystem mechanisms.
     */
    cnor_fs_ext2_reader_t reader;
    /**
     * @brief Checked filesystem geometry.
     */
    cnor_fs_ext2_super_t super;
    /**
     * @brief Stable caller-owned open-file slots.
     */
    cnor_fs_ext2_slot_t *slots;
    /**
     * @brief Number of accessible slots.
     */
    lh_size_t count;
    /**
     * @brief Native provider to mount through VFS.
     */
    cnor_fs_t fs;
};
/**
 * @brief Alias for an independent ext2 volume.
 */
typedef struct cnor_fs_ext2 cnor_fs_ext2_t;

/**
 * @brief Validate the superblock and initialize a read-only volume.
 * The caller serializes access and keeps the media immutable until unmount.
 * @param[out] volume Fresh stable storage, not currently mounted.
 * @param[in] block Initialized provider kept live until unmount.
 * @param[in] base Byte offset of the filesystem on the provider.
 * @param[in] length Accessible volume bytes; may include unused trailing space.
 * @param[out] slots Stable caller-owned open-file slots.
 * @param[in] count Number of slots, nonzero and within native cookie range.
 * @param[out] scratch At least one logical block, disjoint from all other buffers and media.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true for a supported filesystem inside the supplied extent.
 */
lh_bool_t
cnor_fs_ext2_init(cnor_fs_ext2_t *volume, const cnor_fs_block_t *block, lh_uint64_t base,
                  lh_uint64_t length, cnor_fs_ext2_slot_t *slots, lh_size_t count,
                  lh_uint8_t *scratch, lh_size_t scratch_size);

/**
 * @brief Resolve a live native cookie to its stable open slot.
 * @param[in,out] volume Live serialized volume.
 * @param[in] cookie Native slot index plus one.
 * @return Borrowed open slot or null.
 */
cnor_fs_ext2_slot_t *
cnor_fs_ext2_open_slot(cnor_fs_ext2_t *volume, lh_uint32_t cookie);

#endif /* CNOR_FS_EXT2_H */
