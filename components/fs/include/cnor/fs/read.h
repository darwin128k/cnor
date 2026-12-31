/**
 * @file
 * @brief Native filesystem offset-read callback.
 */
#ifndef CNOR_FS_READ_H
#define CNOR_FS_READ_H

#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Read bytes from a live native open cookie at an explicit offset.
 * @param[in,out] context Serialized live filesystem state.
 * @param[in] file Native open cookie.
 * @param[in] offset File byte offset.
 * @param[out] data Writable buffer of requested bytes.
 * @param[in] size Maximum requested bytes.
 * @param[out] actual Number of bytes read; zero at EOF.
 * @return true on success, false on I/O failure; buffer may be partially modified.
 */
typedef lh_bool_t (*cnor_fs_read_fn_t)(void *context, lh_u32_t file, lh_u64_t offset, lh_u8_t *data,
                                       lh_usize_t size, lh_usize_t *actual);

#endif /* CNOR_FS_READ_H */
