/**
 * @file
 * @brief Opt-in fixed-length FAT16 and FAT32 overwrite adapter.
 */
#ifndef CNOR_FAT_WRITE_H
#define CNOR_FAT_WRITE_H

#include "adapters/storage/fat/fat.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize an existing, exclusively owned FAT volume for bounded overwrite.
 * The caller must provision a trusted, clean and independently consistency-checked volume.
 * In particular, files and directories must not share allocated clusters.
 * The adapter does not perform a full filesystem check or repair cross-linked allocations.
 * Existing files may be overwritten, but not extended, truncated, created or renamed.
 * Directory records, allocation tables, timestamps and archive attributes remain unchanged.
 * The caller serializes access, and no other actor may mutate the backing media while mounted.
 * The block provider must support writes and flush, and both volume ends must be block-aligned.
 * A successful nonempty native write includes a successful provider flush.
 * I/O failure may leave partial changes; this is not a journal or an atomic transaction.
 * @param[out] volume Fresh stable storage, not currently mounted.
 * @param[in] kind Required FAT16 or FAT32 variant.
 * @param[in] block Initialized provider kept live until unmount.
 * @param[in] base Byte offset of the partition on the provider.
 * @param[in] length Accessible volume bytes, including any unused trailing space.
 * @param[out] slots Stable caller-owned open-file slots.
 * @param[in] count Number of slots, nonzero and within native cookie range.
 * @param[out] scratch At least one logical block, disjoint from all other buffers and media.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true when the writable provider is initialized and safe geometry is established.
 */
cnor_bool_t
cnor_fat_write_init(cnor_fat_t *volume, cnor_fat_kind_t kind, const cnor_block_t *block,
                    cnor_uint64_t base, cnor_uint64_t length, cnor_fat_slot_t *slots,
                    cnor_size_t count, cnor_uint8_t *scratch, cnor_size_t scratch_size);

#endif /* CNOR_FAT_WRITE_H */
