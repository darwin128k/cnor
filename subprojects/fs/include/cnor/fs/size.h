/**
 * @file
 * @brief Native filesystem file-size query callback.
 */
#ifndef CNOR_FS_SIZE_H
#define CNOR_FS_SIZE_H

#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Query a live file's current size.
 * @param[in,out] context Serialized filesystem state.
 * @param[in] file Native open cookie.
 * @param[out] bytes Writable file length in bytes.
 * @return true on success.
 */
typedef cnor_bool_t (*cnor_fs_size_fn_t)(void *context, cnor_uint32_t file, cnor_uint64_t *bytes);

#endif /* CNOR_FS_SIZE_H */
