/**
 * @file
 * @brief Synchronous logical block read callback.
 */
#ifndef CNOR_FS_BLOCK_READ_H
#define CNOR_FS_BLOCK_READ_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Read one validated contiguous block range.
 * @param[in,out] context Live serialized provider state.
 * @param[in] first First logical block index.
 * @param[in] count Number of complete blocks.
 * @param[out] data Writable buffer large enough for the validated range.
 * @return true on complete transfer; a failed transfer may modify the buffer.
 */
typedef lh_bool_t (*cnor_fs_block_read_fn_t)(void *context, lh_u64_t first, lh_usize_t count,
                                             lh_u8_t *data);

#endif /* CNOR_FS_BLOCK_READ_H */
