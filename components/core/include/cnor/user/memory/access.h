/**
 * @file
 * @brief Checked copy binding of one process, shared by its system calls.
 */
#ifndef CNOR_USER_MEMORY_ACCESS_H
#define CNOR_USER_MEMORY_ACCESS_H

#include "cnor/process/pages.h"
#include "cnor/user/memory/read.h"
#include "cnor/user/memory/write.h"

/**
 * @brief Pages that a process owns and the native way to reach them.
 */
struct cnor_user_memory_access
{
    /**
     * @brief Borrowed private page set of the process.
     */
    const cnor_process_pages_t *pages;
    /**
     * @brief Native reader for checked user addresses.
     */
    cnor_user_read_fn_t read;
    /**
     * @brief Native writer for checked user addresses.
     */
    cnor_user_write_fn_t write;
    /**
     * @brief Borrowed state of reader and writer.
     */
    void *context;
};
/**
 * @brief Alias for the checked copy binding of one process.
 */
typedef struct cnor_user_memory_access cnor_user_memory_access_t;

#endif /* CNOR_USER_MEMORY_ACCESS_H */
