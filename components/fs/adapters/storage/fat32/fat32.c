/**
 * @file
 * @brief FAT32-specific entry point into the common read-only FAT mechanism.
 */
#include "adapters/storage/fat32/fat32.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_fat32_init(cnor_fat32_t *volume, const cnor_block_t *block, cnor_uint64_t base,
                cnor_uint64_t length, cnor_fat32_slot_t *slots, cnor_size_t count,
                cnor_uint8_t *scratch, cnor_size_t scratch_size)
{
    return cnor_fat_init(volume, CNOR_FAT_KIND_32, block, base, length, slots, count, scratch,
                         scratch_size);
}
