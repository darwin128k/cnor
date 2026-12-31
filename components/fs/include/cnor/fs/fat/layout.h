/**
 * @file
 * @brief Validated volume geometry and bounded byte access.
 */
#ifndef CNOR_FS_FAT_LAYOUT_H
#define CNOR_FS_FAT_LAYOUT_H

#include "cnor/fs/fat.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Decode an unaligned little-endian word.
 * @param[in] data Two readable bytes.
 * @return Decoded word.
 */
lh_u16_t
cnor_fs_fat_word(const lh_u8_t *data);

/**
 * @brief Decode an unaligned little-endian double word.
 * @param[in] data Four readable bytes.
 * @return Decoded double word.
 */
lh_u32_t
cnor_fs_fat_dword(const lh_u8_t *data);

/**
 * @brief Read bytes strictly within the supplied volume extent.
 * @param[in] volume Live serialized volume.
 * @param[in] offset Relative byte offset.
 * @param[out] data Disjoint writable output.
 * @param[in] size Requested bytes.
 * @return true on complete in-range transfer.
 */
lh_bool_t
cnor_fs_fat_read_bytes(const cnor_fs_fat_t *volume, lh_u64_t offset, lh_u8_t *data,
                       lh_usize_t size);

/**
 * @brief Write bytes strictly within the volume extent, preserving their neighbors.
 * @param[in] volume Live serialized volume.
 * @param[in] offset Relative byte offset.
 * @param[in] data Readable source, disjoint from the scratch.
 * @param[in] size Requested bytes.
 * @return true on complete in-range transfer; false also for a read-only provider.
 */
lh_bool_t
cnor_fs_fat_write_bytes(const cnor_fs_fat_t *volume, lh_u64_t offset, const lh_u8_t *data,
                        lh_usize_t size);

/**
 * @brief Write zeros strictly within the volume extent, preserving their neighbors.
 * @param[in] volume Live serialized volume.
 * @param[in] offset Relative byte offset.
 * @param[in] size Requested bytes.
 * @return true on complete in-range transfer; false also for a read-only provider.
 */
lh_bool_t
cnor_fs_fat_zero_bytes(const cnor_fs_fat_t *volume, lh_u64_t offset, lh_u32_t size);

/**
 * @brief Parse and validate FAT BPB geometry before any directory access.
 * @param[in,out] volume Candidate volume with checked provider extent.
 * @return true for a supported FAT layout with sufficient allocation entries.
 */
lh_bool_t
cnor_fs_fat_geometry(cnor_fs_fat_t *volume);

#endif /* CNOR_FS_FAT_LAYOUT_H */
