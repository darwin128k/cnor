/**
 * @file
 * @brief Native filesystem offset-write callback.
 */
#ifndef CNOR_FS_WRITE_H
#define CNOR_FS_WRITE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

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
typedef bool (*cnor_fs_write_fn_t)(void *context, uint32_t file, uint64_t offset,
                                   const uint8_t *data, size_t size, size_t *actual);
#endif
