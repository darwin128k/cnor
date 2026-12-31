/**
 * @file
 * @brief One named system call table entry.
 */
#ifndef CNOR_SYSCALL_ENTRY_H
#define CNOR_SYSCALL_ENTRY_H

#include "cnor/syscall/handler.h"
#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Immutable mapping from a system call number to a kernel handler.
 */
struct cnor_syscall_entry
{
    /**
     * @brief Numeric operation identifier.
     */
    lh_u32_t number;
    /**
     * @brief Required kernel operation.
     */
    cnor_syscall_handler_fn_t handler;
};
/**
 * @brief Alias for a system call table entry.
 */
typedef struct cnor_syscall_entry cnor_syscall_entry_t;

#endif /* CNOR_SYSCALL_ENTRY_H */
