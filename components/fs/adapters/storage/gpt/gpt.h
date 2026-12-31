/**
 * @file
 * @brief Read and validate a GUID partition table over a block provider.
 */
#ifndef CNOR_GPT_H
#define CNOR_GPT_H

#include "cnor/block.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Validated partition extent and identity from a GUID partition table.
 *
 * Logical block numbers refer to the provider's logical blocks, which are the
 * unit used by the on-disk table.
 */
struct cnor_gpt_partition
{
    /**
     * @brief Partition type identifier bytes, in table order.
     */
    cnor_uint8_t type[16u];
    /**
     * @brief Partition unique identifier bytes, in table order.
     */
    cnor_uint8_t id[16u];
    /**
     * @brief Byte offset of the partition on the provider.
     */
    cnor_uint64_t base;
    /**
     * @brief Accessible partition length in bytes.
     */
    cnor_uint64_t length;
    /**
     * @brief Raw partition attributes field.
     */
    cnor_uint64_t attributes;
};
/**
 * @brief Alias for one validated GUID partition extent.
 */
typedef struct cnor_gpt_partition cnor_gpt_partition_t;

/**
 * @brief Working storage for the ranges of validated table entries.
 *
 * The adapter checks that no two allocated partitions overlap, which needs
 * one range per allocated entry. The caller owns this storage and keeps it
 * live for the duration of the call.
 */
struct cnor_gpt_range
{
    /**
     * @brief First logical block of the partition.
     */
    cnor_uint64_t first;
    /**
     * @brief Last logical block of the partition.
     */
    cnor_uint64_t last;
};
/**
 * @brief Alias for one validated partition range.
 */
typedef struct cnor_gpt_range cnor_gpt_range_t;

/**
 * @brief Read one ordinary partition after checking the whole table.
 *
 * The protective record, both header copies, the header checksum, the entry
 * array checksum, entry bounds and entry overlap are all validated before any
 * partition is reported. Unknown or unallocated entries are not reported.
 * @param[in] block Initialized provider whose logical block is the table unit.
 * @param[in] index Zero-based entry index below the entry count.
 * @param[out] partition Validated partition, unchanged on failure.
 * @param[out] ranges Caller-owned working storage for validated entry ranges.
 * @param[in] range_capacity Number of range slots in ranges.
 * @param[out] scratch At least one logical block, disjoint from provider media.
 * @param[in] scratch_size Accessible scratch bytes.
 * @return true for a valid allocated in-range partition.
 */
cnor_bool_t
cnor_gpt_read(const cnor_block_t *block, unsigned index, cnor_gpt_partition_t *partition,
              cnor_gpt_range_t *ranges, cnor_size_t range_capacity, cnor_uint8_t *scratch,
              cnor_size_t scratch_size);

#endif /* CNOR_GPT_H */
