/**
 * @file
 * @brief Console input callback contract.
 */
#ifndef CNOR_CONSOLE_READER_CALLBACK_H
#define CNOR_CONSOLE_READER_CALLBACK_H

#include "cnor/console/reader/status.h"
#include "lh/core/size.h"

/**
 * @brief Read the bytes that are available now, without waiting for more.
 * @param[in,out] context Borrowed provider state.
 * @param[out] data Writable buffer of capacity bytes; not terminated.
 * @param[in] capacity Nonzero buffer size in bytes.
 * @param[out] size Number of delivered bytes; zero unless the result is DATA.
 * @return DATA, EMPTY, LOST once for every loss, or INVALID.
 *
 * The provider serializes the call with its own interrupt handler.
 */
typedef cnor_console_reader_status_t (*cnor_console_read_fn_t)(void *context, char *data,
                                                               lh_usize_t capacity,
                                                               lh_usize_t *size);

#endif /* CNOR_CONSOLE_READER_CALLBACK_H */
