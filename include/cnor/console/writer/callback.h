/**
 * @file
 * @brief Diagnostic output callback contract.
 */
#ifndef CNOR_CONSOLE_WRITER_CALLBACK_H
#define CNOR_CONSOLE_WRITER_CALLBACK_H
#include <stddef.h>
#include <stdbool.h>

/**
 * @brief Write bytes through a selected diagnostic output provider.
 * @param[in,out] context Borrowed provider state.
 * @param[in] data Readable byte sequence; NULL is invalid unless size is zero.
 * @param[in] size Number of bytes to write.
 * @return true if all bytes are written, false on failure; partial output is possible.
 */
typedef bool (*cnor_console_write_fn_t)(void *context, const char *data, size_t size);

#endif
