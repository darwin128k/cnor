/**
 * @file
 * @brief Transport-independent logical block geometry.
 */
#ifndef CNOR_FS_BLOCK_GEOMETRY_H
#define CNOR_FS_BLOCK_GEOMETRY_H

#include "lh/numeric/fixed/types.h"

/**
 * @brief Fixed logical block count and bytes per block.
 */
struct cnor_fs_block_geometry
{
    /**
     * @brief Nonzero power-of-two logical block size in bytes.
     */
    lh_uint32_t bytes;
    /**
     * @brief Nonzero number of addressable blocks.
     */
    lh_uint64_t count;
};
/**
 * @brief Alias for block geometry.
 */
typedef struct cnor_fs_block_geometry cnor_fs_block_geometry_t;

#endif /* CNOR_FS_BLOCK_GEOMETRY_H */
