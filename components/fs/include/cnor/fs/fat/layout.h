/**
 * @file
 * @brief Validated volume geometry and bounded byte access.
 */
#ifndef CNOR_FS_FAT_LAYOUT_H
#define CNOR_FS_FAT_LAYOUT_H

#include "cnor/fs/fat.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief Decode an unaligned little-endian word.
 * @param[in] data Two readable bytes.
 * @return Decoded word.
 */
lh_uint16_t
cnor_fs_fat_word(const lh_uint8_t *data);

/**
 * @brief Decode an unaligned little-endian double word.
 * @param[in] data Four readable bytes.
 * @return Decoded double word.
 */
lh_uint32_t
cnor_fs_fat_dword(const lh_uint8_t *data);

/**
 * @brief Read bytes strictly within the supplied volume extent.
 * @param[in] volume Live serialized volume.
 * @param[in] offset Relative byte offset.
 * @param[out] data Disjoint writable output.
 * @param[in] size Requested bytes.
 * @return true on complete in-range transfer.
 */
lh_bool_t
cnor_fs_fat_read_bytes(const cnor_fs_fat_t *volume, lh_uint64_t offset, lh_uint8_t *data,
                       lh_size_t size);

/**
 * @brief Parse and validate FAT BPB geometry before any directory access.
 * @param[in,out] volume Candidate volume with checked provider extent.
 * @return true for a supported FAT layout with sufficient allocation entries.
 */
lh_bool_t
cnor_fs_fat_geometry(cnor_fs_fat_t *volume);

#endif /* CNOR_FS_FAT_LAYOUT_H */
