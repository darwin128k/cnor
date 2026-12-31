/**
 * @file
 * @brief Native filesystem file-length change callback.
 */
#ifndef CNOR_FS_RESIZE_H
#define CNOR_FS_RESIZE_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Set the length of a live writable native cookie.
 * @param[in,out] context Serialized live filesystem state.
 * @param[in] file Native open cookie.
 * @param[in] size New length in bytes; added bytes read as zero.
 * @return true once the new length is stored; false if there is no room, if the
 * file is open elsewhere, or on an I/O failure.
 */
typedef lh_bool_t (*cnor_fs_resize_fn_t)(void *context, lh_u32_t file, lh_u64_t size);

#endif /* CNOR_FS_RESIZE_H */
