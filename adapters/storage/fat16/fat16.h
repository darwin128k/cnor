/**
 * @file
 * @brief Optional read-only FAT16 filesystem over the native block contract.
 */
#ifndef CNOR_FAT16_H
#define CNOR_FAT16_H
#include "adapters/storage/fat16/geometry.h"
#include "adapters/storage/fat16/slot.h"
#include "cnor/block.h"
#include "cnor/fs.h"

/**
 * @brief Serialized volume backed by an immutable FAT16 partition or image.
 * No global state, allocation, partition parsing or hosted library is required.
 */
struct cnor_fat16
{
    /**
     * @brief Borrowed readable block provider.
     */
    const cnor_block_t *block;
    /**
     * @brief Byte offset of the partition on the block provider.
     */
    uint64_t base;
    /**
     * @brief Validated volume length in bytes.
     */
    uint64_t length;
    /**
     * @brief Checked FAT16 layout.
     */
    cnor_fat16_geometry_t geometry;
    /**
     * @brief Stable caller-owned open-file slots.
     */
    cnor_fat16_slot_t *slots;
    /**
     * @brief Number of accessible slots.
     */
    size_t count;
    /**
     * @brief Disjoint logical-block transfer scratch.
     */
    uint8_t *scratch;
    /**
     * @brief Accessible scratch size in bytes.
     */
    size_t scratch_size;
    /**
     * @brief Read-only provider to mount through VFS.
     */
    cnor_fs_t fs;
};
/**
 * @brief Alias for an independent FAT16 volume.
 */
typedef struct cnor_fat16 cnor_fat16_t;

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
bool
cnor_fat16_init(cnor_fat16_t *volume, const cnor_block_t *block, uint64_t base, uint64_t length,
                cnor_fat16_slot_t *slots, size_t count, uint8_t *scratch, size_t scratch_size);
#endif
