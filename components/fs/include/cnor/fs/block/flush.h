/**
 * @file
 * @brief Explicit block provider flush callback.
 */
#ifndef CNOR_FS_BLOCK_FLUSH_H
#define CNOR_FS_BLOCK_FLUSH_H

#include "lh/core/bool.h"

/**
 * @brief Flush buffered writes within the provider's durability guarantees.
 * @param[in,out] context Live serialized provider state.
 * @return true on successful flush.
 */
typedef lh_bool_t (*cnor_fs_block_flush_fn_t)(void *context);

#endif /* CNOR_FS_BLOCK_FLUSH_H */
