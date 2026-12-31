/**
 * @file
 * @brief Immutable native block provider descriptor.
 */
#ifndef CNOR_FS_BLOCK_STATE_H
#define CNOR_FS_BLOCK_STATE_H

#include "cnor/fs/block/geometry.h"
#include "cnor/fs/block/read.h"
#include "cnor/fs/block/write.h"
#include "cnor/fs/block/flush.h"

/**
 * @brief Synchronous block device, with no filesystem or allocation policy.
 * Consumers serialize transfers for the lifetime of the borrowed descriptor.
 */
struct cnor_fs_block
{
    /**
     * @brief Fixed validated geometry.
     */
    cnor_fs_block_geometry_t geometry;
    /**
     * @brief Required block reader.
     */
    cnor_fs_block_read_fn_t read;
    /**
     * @brief Optional writer; null means read-only.
     */
    cnor_fs_block_write_fn_t write;
    /**
     * @brief Optional explicit flush; null means unsupported.
     */
    cnor_fs_block_flush_fn_t flush;
    /**
     * @brief Live provider state.
     */
    void *context;
};
/**
 * @brief Alias for one block device interface.
 */
typedef struct cnor_fs_block cnor_fs_block_t;

#endif /* CNOR_FS_BLOCK_STATE_H */
