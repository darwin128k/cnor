/**
 * @file
 * @brief Validated volume geometry and bounded byte access.
 */
#ifndef CNOR_FAT_LAYOUT_H
#define CNOR_FAT_LAYOUT_H

#include "adapters/storage/fat/fat.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Decode an unaligned little-endian word.
 * @param[in] data Two readable bytes.
 * @return Decoded word.
 */
cnor_uint16_t
cnor_fat_word(const cnor_uint8_t *data);

/**
 * @brief Decode an unaligned little-endian double word.
 * @param[in] data Four readable bytes.
 * @return Decoded double word.
 */
cnor_uint32_t
cnor_fat_dword(const cnor_uint8_t *data);

/**
 * @brief Read bytes strictly within the supplied volume extent.
 * @param[in] volume Live serialized volume.
 * @param[in] offset Relative byte offset.
 * @param[out] data Disjoint writable output.
 * @param[in] size Requested bytes.
 * @return true on complete in-range transfer.
 */
cnor_bool_t
cnor_fat_read_bytes(const cnor_fat_t *volume, cnor_uint64_t offset, cnor_uint8_t *data,
                    cnor_size_t size);

/**
 * @brief Parse and validate FAT BPB geometry before any directory access.
 * @param[in,out] volume Candidate volume with checked provider extent.
 * @return true for a supported FAT layout with sufficient allocation entries.
 */
cnor_bool_t
cnor_fat_geometry(cnor_fat_t *volume);

#endif /* CNOR_FAT_LAYOUT_H */
