/**
 * @file
 * @brief Native filesystem offset-write callback.
 */
#ifndef CNOR_FS_WRITE_H
#define CNOR_FS_WRITE_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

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
typedef cnor_bool_t (*cnor_fs_write_fn_t)(void *context, cnor_uint32_t file, cnor_uint64_t offset,
                                          const cnor_uint8_t *data, cnor_size_t size,
                                          cnor_size_t *actual);

#endif /* CNOR_FS_WRITE_H */
