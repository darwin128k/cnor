/**
 * @file
 * @brief Optional nonblocking console input contract.
 *
 * The counterpart of the console writer. The provider owns its context;
 * the kernel need not have an input provider.
 */
#ifndef CNOR_CONSOLE_READER_H
#define CNOR_CONSOLE_READER_H

#include "cnor/console/reader/callback.h"

/**
 * @brief Borrowed callback and its context; no device details are exposed.
 */
struct cnor_console_reader
{
    /**
     * @brief Required read callback when the provider is installed.
     */
    cnor_console_read_fn_t read;
    /**
     * @brief Provider-owned state.
     */
    void *context;
};
/**
 * @brief Alias for the named console reader structure.
 */
typedef struct cnor_console_reader cnor_console_reader_t;

#endif /* CNOR_CONSOLE_READER_H */
