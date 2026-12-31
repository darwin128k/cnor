/**
 * @file
 * @brief FAT32-specific entry point into the common read-only FAT mechanism.
 */
#include "adapters/storage/fat32/fat32.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"

lh_bool_t
cnor_fat32_init(cnor_fat32_t *volume, const cnor_block_t *block, lh_uint64_t base,
                lh_uint64_t length, cnor_fat32_slot_t *slots, lh_size_t count, lh_uint8_t *scratch,
                lh_size_t scratch_size)
{
    return cnor_fat_init(volume, CNOR_FAT_KIND_32, block, base, length, slots, count, scratch,
                         scratch_size);
}
