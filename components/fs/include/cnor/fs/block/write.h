/**
 * @file
 * @brief Synchronous logical block write callback.
 */
#ifndef CNOR_FS_BLOCK_WRITE_H
#define CNOR_FS_BLOCK_WRITE_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Write one validated contiguous block range.
 * @param[in,out] context Live serialized provider state.
 * @param[in] first First logical block index.
 * @param[in] count Number of complete blocks.
 * @param[in] data Readable source bytes for the validated range.
 * @return true on complete transfer; a failed transfer may modify storage.
 */
typedef lh_bool_t (*cnor_fs_block_write_fn_t)(void *context, lh_u64_t first, lh_usize_t count,
                                              const lh_u8_t *data);

#endif /* CNOR_FS_BLOCK_WRITE_H */
