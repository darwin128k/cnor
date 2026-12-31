/**
 * @file
 * @brief Block group descriptors of an ext2 filesystem.
 */
#ifndef CNOR_EXT2_GROUP_H
#define CNOR_EXT2_GROUP_H

#include "adapters/storage/ext2/reader.h"
#include "adapters/storage/ext2/superblock.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Positions of the metadata of one block group.
 */
struct cnor_ext2_group
{
    /**
     * @brief First block of the block bitmap.
     */
    cnor_uint32_t block_bitmap;
    /**
     * @brief First block of the inode bitmap.
     */
    cnor_uint32_t inode_bitmap;
    /**
     * @brief First block of the inode table.
     */
    cnor_uint32_t inode_table;
};
/**
 * @brief Alias for one block group descriptor.
 */
typedef struct cnor_ext2_group cnor_ext2_group_t;

/**
 * @brief Read and validate the descriptor of one block group.
 * @param[in] reader Live volume view.
 * @param[in] super Checked filesystem geometry.
 * @param[in] group Zero-based group index.
 * @param[out] result Writable descriptor, unchanged on failure.
 * @return true for a readable descriptor with metadata inside the filesystem.
 */
cnor_bool_t
cnor_ext2_group_read(const cnor_ext2_reader_t *reader, const cnor_ext2_super_t *super,
                     cnor_uint32_t group, cnor_ext2_group_t *result);

#endif /* CNOR_EXT2_GROUP_H */
