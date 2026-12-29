/**
 * @file
 * @brief Validated volume geometry and bounded byte access.
 */
#ifndef CNOR_FAT_LAYOUT_H
#define CNOR_FAT_LAYOUT_H
#include "adapters/storage/fat/fat.h"

/**
 * @brief Decode an unaligned little-endian word.
 * @param[in] data Two readable bytes.
 * @return Decoded word.
 */
uint16_t
cnor_fat_word(const uint8_t *data);

/**
 * @brief Decode an unaligned little-endian double word.
 * @param[in] data Four readable bytes.
 * @return Decoded double word.
 */
uint32_t
cnor_fat_dword(const uint8_t *data);

/**
 * @brief Read bytes strictly within the supplied volume extent.
 * @param[in] volume Live serialized volume.
 * @param[in] offset Relative byte offset.
 * @param[out] data Disjoint writable output.
 * @param[in] size Requested bytes.
 * @return true on complete in-range transfer.
 */
bool
cnor_fat_read_bytes(const cnor_fat_t *volume, uint64_t offset, uint8_t *data, size_t size);

/**
 * @brief Parse and validate FAT BPB geometry before any directory access.
 * @param[in,out] volume Candidate volume with checked provider extent.
 * @return true for a supported FAT layout with sufficient allocation entries.
 */
bool
cnor_fat_geometry(cnor_fat_t *volume);
#endif
