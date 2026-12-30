/**
 * @file
 * @brief FAT16-specific entry point into the common read-only FAT mechanism.
 */
#include "adapters/storage/fat16/fat16.h"

bool
cnor_fat16_init(cnor_fat16_t *volume, const cnor_block_t *block, uint64_t base, uint64_t length,
                cnor_fat16_slot_t *slots, size_t count, uint8_t *scratch, size_t scratch_size)
{
    return cnor_fat_init(volume, CNOR_FAT_KIND_16, block, base, length, slots, count, scratch,
                         scratch_size);
}
