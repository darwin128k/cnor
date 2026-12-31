/**
 * @file
 * @brief Native filesystem offset-write callback.
 */
#ifndef CNOR_FS_WRITE_H
#define CNOR_FS_WRITE_H

#include "lh/numeric/fixed/types.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Write bytes to a live writable native cookie at an explicit offset.
 * @param[in,out] context Serialized live filesystem state.
 * @param[in] file Native open cookie.
 * @param[in] offset File byte offset.
 * @param[in] data Readable source of requested bytes.
 * @param[in] size Maximum requested bytes.
 * @param[out] actual Number of bytes written.
 * @return true on success, false on I/O failure; storage may be partially changed.
 */
typedef lh_bool_t (*cnor_fs_write_fn_t)(void *context, lh_uint32_t file, lh_uint64_t offset,
                                        const lh_uint8_t *data, lh_size_t size, lh_size_t *actual);

#endif /* CNOR_FS_WRITE_H */
