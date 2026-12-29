/**
 * @file
 * @brief Native filesystem file-size query callback.
 */
#ifndef CNOR_FS_SIZE_H
#define CNOR_FS_SIZE_H
#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Query a live file's current size.
 * @param[in,out] context Serialized filesystem state.
 * @param[in] file Native open cookie.
 * @param[out] bytes Writable file length in bytes.
 * @return true on success.
 */
typedef bool (*cnor_fs_size_fn_t)(void *context, uint32_t file, uint64_t *bytes);
#endif
