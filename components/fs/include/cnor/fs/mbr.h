/**
 * @file
 * @brief Read and validate a primary MBR partition table over a block provider.
 */
#ifndef CNOR_FS_MBR_H
#define CNOR_FS_MBR_H

#include "cnor/fs/block.h"
#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief Validated primary MBR partition with byte extent.
 */
struct cnor_fs_mbr_partition
{
    /**
     * @brief MBR partition type byte.
     */
    lh_uint8_t type;
    /**
     * @brief Byte offset on the logical block provider.
     */
    lh_uint64_t base;
    /**
     * @brief Accessible partition length in bytes.
     */
    lh_uint64_t length;
};
/**
 * @brief Alias for one primary partition extent.
 */
typedef struct cnor_fs_mbr_partition cnor_fs_mbr_partition_t;

/**
 * @brief Read an ordinary primary partition after checking the whole table.
 * Extended and protective records are not exposed as ordinary filesystems.
 * @param[in] block Initialized provider with logical blocks at least 512 bytes.
 * @param[in] index Zero-based primary entry index (0 through 3).
 * @param[out] partition Validated partition, unchanged on failure.
 * @param[out] scratch At least one logical block, disjoint from provider media and result.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true for a valid nonoverlapping in-range primary partition.
 */
lh_bool_t
cnor_fs_mbr_read(const cnor_fs_block_t *block, unsigned index, cnor_fs_mbr_partition_t *partition,
                 lh_uint8_t *scratch, lh_size_t scratch_size);

#endif /* CNOR_FS_MBR_H */
