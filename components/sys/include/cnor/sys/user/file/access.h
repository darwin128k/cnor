/**
 * @file
 * @brief Trusted checked copy operations and transfer scratch for file syscalls.
 */
#ifndef CNOR_SYS_USER_FILE_ACCESS_H
#define CNOR_SYS_USER_FILE_ACCESS_H

#include "cnor/user/memory.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"

/**
 * @brief Borrowed active-root copy binding independent of filesystem implementation.
 */
struct cnor_sys_user_file_access
{
    /**
     * @brief Process-owned private page set.
     */
    const cnor_process_pages_t *pages;
    /**
     * @brief Required checked native reader.
     */
    cnor_user_read_fn_t read;
    /**
     * @brief Required checked native writer.
     */
    cnor_user_write_fn_t write;
    /**
     * @brief Trusted copy state.
     */
    void *context;
    /**
     * @brief Separate kernel-owned transfer scratch.
     */
    lh_u8_t *scratch;
    /**
     * @brief Maximum bytes per transfer, bounded by the scalar ABI.
     */
    lh_usize_t capacity;
};
/**
 * @brief Alias for a per-process checked copy binding.
 */
typedef struct cnor_sys_user_file_access cnor_sys_user_file_access_t;

#endif /* CNOR_SYS_USER_FILE_ACCESS_H */
