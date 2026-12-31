/**
 * @file
 * @brief Immutable native block provider descriptor.
 */
#ifndef CNOR_BLOCK_STATE_H
#define CNOR_BLOCK_STATE_H

#include "cnor/block/geometry.h"
#include "cnor/block/read.h"
#include "cnor/block/write.h"
#include "cnor/block/flush.h"

/**
 * @brief Synchronous block device, with no filesystem or allocation policy.
 * Consumers serialize transfers for the lifetime of the borrowed descriptor.
 */
struct cnor_block
{
    /**
     * @brief Fixed validated geometry.
     */
    cnor_block_geometry_t geometry;
    /**
     * @brief Required block reader.
     */
    cnor_block_read_fn_t read;
    /**
     * @brief Optional writer; null means read-only.
     */
    cnor_block_write_fn_t write;
    /**
     * @brief Optional explicit flush; null means unsupported.
     */
    cnor_block_flush_fn_t flush;
    /**
     * @brief Live provider state.
     */
    void *context;
};
/**
 * @brief Alias for one block device interface.
 */
typedef struct cnor_block cnor_block_t;

#endif /* CNOR_BLOCK_STATE_H */
