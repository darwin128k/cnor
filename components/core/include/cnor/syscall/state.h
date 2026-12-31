/**
 * @file
 * @brief Borrowed system call table state.
 */
#ifndef CNOR_SYSCALL_STATE_H
#define CNOR_SYSCALL_STATE_H

#include "cnor/syscall/entry.h"
#include "lh/size/types.h"
#include "lh/types/boolean.h"

/**
 * @brief Serialized system call table and dispatch guard.
 */
struct cnor_syscall
{
    /**
     * @brief Borrowed immutable entries.
     */
    const cnor_syscall_entry_t *entries;
    /**
     * @brief Number of entries.
     */
    lh_size_t count;
    /**
     * @brief Whether a handler is already executing.
     */
    lh_bool_t dispatching;
};
/**
 * @brief Alias for one system call dispatcher.
 */
typedef struct cnor_syscall cnor_syscall_t;

#endif /* CNOR_SYSCALL_STATE_H */
