/**
 * @file
 * @brief Transport-independent logical block geometry.
 */
#ifndef CNOR_BLOCK_GEOMETRY_H
#define CNOR_BLOCK_GEOMETRY_H

#include "cnor/types/numeric.h"

/**
 * @brief Fixed logical block count and bytes per block.
 */
struct cnor_block_geometry
{
    /**
     * @brief Nonzero power-of-two logical block size in bytes.
     */
    cnor_uint32_t bytes;
    /**
     * @brief Nonzero number of addressable blocks.
     */
    cnor_uint64_t count;
};
/**
 * @brief Alias for block geometry.
 */
typedef struct cnor_block_geometry cnor_block_geometry_t;

#endif /* CNOR_BLOCK_GEOMETRY_H */
