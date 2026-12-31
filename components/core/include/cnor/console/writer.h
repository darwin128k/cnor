/**
 * @file
 * @brief Optional output contract for diagnostics.
 *
 * The provider owns its context; the kernel need not have an output provider.
 */
#ifndef CNOR_CONSOLE_WRITER_H
#define CNOR_CONSOLE_WRITER_H

#include "cnor/console/writer/callback.h"

/**
 * @brief Borrowed callback and its context; no device details are exposed.
 */
struct cnor_console_writer
{
    /**
     * @brief Required write callback when the provider is installed.
     */
    cnor_console_write_fn_t write;
    /**
     * @brief Provider-owned state.
     */
    void *context;
};
/**
 * @brief Alias for the named console writer structure.
 */
typedef struct cnor_console_writer cnor_console_writer_t;

#endif /* CNOR_CONSOLE_WRITER_H */
