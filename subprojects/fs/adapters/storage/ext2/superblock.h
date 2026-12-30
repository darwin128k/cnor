/**
 * @file
 * @brief Validation of the ext2 superblock.
 */
#ifndef CNOR_EXT2_SUPERBLOCK_H
#define CNOR_EXT2_SUPERBLOCK_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Checked geometry of one ext2 filesystem.
 */
struct cnor_ext2_super
{
    /**
     * @brief Number of inodes in the filesystem.
     */
    cnor_uint32_t inodes_count;
    /**
     * @brief Number of blocks in the filesystem.
     */
    cnor_uint32_t blocks_count;
    /**
     * @brief First block of the data region.
     */
    cnor_uint32_t first_data_block;
    /**
     * @brief Block size in bytes.
     */
    cnor_uint32_t block_bytes;
    /**
     * @brief Base-two logarithm of the block size.
     */
    cnor_uint32_t block_shift;
    /**
     * @brief Number of blocks in one block group.
     */
    cnor_uint32_t blocks_per_group;
    /**
     * @brief Number of inodes in one block group.
     */
    cnor_uint32_t inodes_per_group;
    /**
     * @brief Number of block groups.
     */
    cnor_uint32_t groups;
    /**
     * @brief First inode that may be used.
     */
    cnor_uint32_t first_inode;
    /**
     * @brief Inode size in bytes.
     */
    cnor_uint32_t inode_bytes;
    /**
     * @brief Filesystem revision.
     */
    cnor_uint32_t revision;
    /**
     * @brief Compatible feature mask.
     */
    cnor_uint32_t feature_compat;
    /**
     * @brief Incompatible feature mask.
     */
    cnor_uint32_t feature_incompat;
    /**
     * @brief Read-only compatible feature mask.
     */
    cnor_uint32_t feature_ro_compat;
};
/**
 * @brief Alias for one checked filesystem geometry.
 */
typedef struct cnor_ext2_super cnor_ext2_super_t;

/**
 * @brief Parse and validate one ext2 superblock.
 * @param[in] data Complete superblock bytes.
 * @param[out] super Writable geometry, unchanged on failure.
 * @return true for a supported filesystem with consistent counts.
 *
 * An unknown feature bit, an unsupported block or inode size, an unsupported
 * revision and an inconsistent count are all rejected rather than guessed.
 */
cnor_bool_t
cnor_ext2_super_parse(const cnor_uint8_t *data, cnor_ext2_super_t *super);

#endif /* CNOR_EXT2_SUPERBLOCK_H */
