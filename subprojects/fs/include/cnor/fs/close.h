/**
 * @file
 * @brief Native filesystem close callback.
 */
#ifndef CNOR_FS_CLOSE_H
#define CNOR_FS_CLOSE_H
#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Close one live native open cookie.
 * @param[in,out] context Serialized filesystem state.
 * @param[in] file Native open cookie.
 * @return true when released, false when the close must be retried.
 */
typedef bool (*cnor_fs_close_fn_t)(void *context, uint32_t file);
#endif
