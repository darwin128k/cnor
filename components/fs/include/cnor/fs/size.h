/**
 * @file
 * @brief Native filesystem file-size query callback.
 */
#ifndef CNOR_FS_SIZE_H
#define CNOR_FS_SIZE_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Query a live file's current size.
 * @param[in,out] context Serialized filesystem state.
 * @param[in] file Native open cookie.
 * @param[out] bytes Writable file length in bytes.
 * @return true on success.
 */
typedef lh_bool_t (*cnor_fs_size_fn_t)(void *context, lh_u32_t file, lh_u64_t *bytes);

#endif /* CNOR_FS_SIZE_H */
