/**
 * @file
 * @brief Diagnostic output callback contract.
 */
#ifndef LH_CONSOLE_WRITER_CALLBACK_H
#define LH_CONSOLE_WRITER_CALLBACK_H

#include "lh/types/size.h"
#include "lh/types/boolean.h"

/**
 * @brief Write bytes through a selected diagnostic output provider.
 * @param[in,out] context Borrowed provider state.
 * @param[in] data Readable byte sequence; A null pointer is invalid unless size is zero.
 * @param[in] size Number of bytes to write.
 * @return true if all bytes are written, false on failure; partial output is possible.
 */
typedef lh_bool_t (*lh_console_write_fn_t)(void *context, const char *data, lh_size_t size);

#endif /* LH_CONSOLE_WRITER_CALLBACK_H */
