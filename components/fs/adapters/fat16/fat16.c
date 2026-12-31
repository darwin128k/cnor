/**
 * @file
 * @brief FAT16-specific entry point into the common read-only FAT mechanism.
 */
#include "cnor/fs/fat16.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

lh_bool_t
cnor_fs_fat16_init(cnor_fs_fat16_t *volume, const cnor_fs_block_t *block, lh_uint64_t base,
                   lh_uint64_t length, cnor_fs_fat16_slot_t *slots, lh_size_t count,
                   lh_uint8_t *scratch, lh_size_t scratch_size)
{
    return cnor_fs_fat_init(volume, CNOR_FS_FAT_KIND_16, block, base, length, slots, count, scratch,
                            scratch_size);
}
