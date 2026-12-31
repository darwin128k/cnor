/**
 * @file
 * @brief Synchronous logical block write callback.
 */
#ifndef CNOR_FS_BLOCK_WRITE_H
#define CNOR_FS_BLOCK_WRITE_H

#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/bool.h"

/**
 * @brief Write one validated contiguous block range.
 * @param[in,out] context Live serialized provider state.
 * @param[in] first First logical block index.
 * @param[in] count Number of complete blocks.
 * @param[in] data Readable source bytes for the validated range.
 * @return true on complete transfer; a failed transfer may modify storage.
 */
typedef lh_bool_t (*cnor_fs_block_write_fn_t)(void *context, lh_uint64_t first, lh_size_t count,
                                              const lh_uint8_t *data);

#endif /* CNOR_FS_BLOCK_WRITE_H */
