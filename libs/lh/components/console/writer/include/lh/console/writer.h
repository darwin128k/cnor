/**
 * @file
 * @brief Optional output contract for diagnostics.
 *
 * The provider owns its context; the kernel need not have an output provider.
 */
#ifndef LH_CONSOLE_WRITER_H
#define LH_CONSOLE_WRITER_H

#include "lh/console/writer/callback.h"

/**
 * @brief Borrowed callback and its context; no device details are exposed.
 */
struct lh_console_writer
{
    /**
     * @brief Required write callback when the provider is installed.
     */
    lh_console_write_fn_t write;
    /**
     * @brief Provider-owned state.
     */
    void *context;
};
/**
 * @brief Alias for the named console writer structure.
 */
typedef struct lh_console_writer lh_console_writer_t;

#endif /* LH_CONSOLE_WRITER_H */
