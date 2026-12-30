/**
 * @file
 * @brief Optional read-only ext2 filesystem over the native block contract.
 */
#ifndef CNOR_EXT2_H
#define CNOR_EXT2_H

#include "adapters/storage/ext2/reader.h"
#include "adapters/storage/ext2/superblock.h"
#include "cnor/block.h"
#include "cnor/fs.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief One stable open-file slot of an ext2 volume.
 */
struct cnor_ext2_slot
{
    /**
     * @brief Inode number of the open object.
     */
    cnor_uint32_t inode;
    /**
     * @brief Length of the open object in bytes.
     */
    cnor_uint64_t size;
    /**
     * @brief Whether the slot holds an open object.
     */
    cnor_bool_t open;
};
/**
 * @brief Alias for one open-file slot.
 */
typedef struct cnor_ext2_slot cnor_ext2_slot_t;

/**
 * @brief Serialized volume backed by an ext2 partition or image.
 * No global state, allocation or hosted library is required.
 */
struct cnor_ext2
{
    /**
     * @brief Borrowed readable block provider.
     */
    const cnor_block_t *block;
    /**
     * @brief Byte offset of the filesystem on the block provider.
     */
    cnor_uint64_t base;
    /**
     * @brief Accessible volume length in bytes.
     */
    cnor_uint64_t length;
    /**
     * @brief Disjoint logical-block transfer scratch.
     */
    cnor_uint8_t *scratch;
    /**
     * @brief Accessible scratch size in bytes.
     */
    cnor_size_t scratch_size;
    /**
     * @brief Bounded view used by the filesystem mechanisms.
     */
    cnor_ext2_reader_t reader;
    /**
     * @brief Checked filesystem geometry.
     */
    cnor_ext2_super_t super;
    /**
     * @brief Stable caller-owned open-file slots.
     */
    cnor_ext2_slot_t *slots;
    /**
     * @brief Number of accessible slots.
     */
    cnor_size_t count;
    /**
     * @brief Native provider to mount through VFS.
     */
    cnor_fs_t fs;
};
/**
 * @brief Alias for an independent ext2 volume.
 */
typedef struct cnor_ext2 cnor_ext2_t;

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
cnor_bool_t
cnor_ext2_init(cnor_ext2_t *volume, const cnor_block_t *block, cnor_uint64_t base,
               cnor_uint64_t length, cnor_ext2_slot_t *slots, cnor_size_t count,
               cnor_uint8_t *scratch, cnor_size_t scratch_size);

/**
 * @brief Resolve a live native cookie to its stable open slot.
 * @param[in,out] volume Live serialized volume.
 * @param[in] cookie Native slot index plus one.
 * @return Borrowed open slot or null.
 */
cnor_ext2_slot_t *
cnor_ext2_open_slot(cnor_ext2_t *volume, cnor_uint32_t cookie);

#endif /* CNOR_EXT2_H */
