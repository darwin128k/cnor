/**
 * @file
 * @brief Native filesystem offset-read callback.
 */
#ifndef CNOR_FS_READ_H
#define CNOR_FS_READ_H

#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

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
typedef cnor_bool_t (*cnor_fs_read_fn_t)(void *context, cnor_uint32_t file, cnor_uint64_t offset,
                                         cnor_uint8_t *data, cnor_size_t size, cnor_size_t *actual);

#endif /* CNOR_FS_READ_H */
