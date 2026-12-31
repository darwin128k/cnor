/**
 * @file
 * @brief Portable scalar system call result.
 */
#ifndef CNOR_SYSCALL_RESULT_H
#define CNOR_SYSCALL_RESULT_H

#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Whether to return to the user continuation or finish its execution.
 */
enum cnor_syscall_action
{
    /**
     * @brief Return to the user continuation.
     */
    CNOR_SYSCALL_RETURN = 0,
    /**
     * @brief Terminate the current user execution with the returned value.
     */
    CNOR_SYSCALL_EXIT,
    /**
     * @brief Suspend after returning the scalar result; resume at the next instruction.
     */
    CNOR_SYSCALL_YIELD,
    /**
     * @brief Suspend after a scheduler wait has been registered.
     */
    CNOR_SYSCALL_BLOCK
};
/**
 * @brief Alias for system call disposition.
 */
typedef enum cnor_syscall_action cnor_syscall_action_t;

/**
 * @brief Common system call status values.
 */
enum cnor_syscall_status
{
    /**
     * @brief Operation succeeded.
     */
    CNOR_SYSCALL_OK = 0,
    /**
     * @brief Unsupported operation number.
     */
    CNOR_SYSCALL_UNSUPPORTED,
    /**
     * @brief Operation denied or invalid.
     */
    CNOR_SYSCALL_DENIED,
    /**
     * @brief Resource or message unavailable without waiting.
     */
    CNOR_SYSCALL_UNAVAILABLE
};
/**
 * @brief Alias for system call status.
 */
typedef enum cnor_syscall_status cnor_syscall_status_t;

/**
 * @brief Normalized result; only status and value are exposed to user registers.
 */
struct cnor_syscall_result
{
    /**
     * @brief Kernel disposition of the user continuation.
     */
    cnor_syscall_action_t action;
    /**
     * @brief Status returned to user code.
     */
    cnor_syscall_status_t status;
    /**
     * @brief Scalar result or process exit code.
     */
    lh_u32_t value;
};
/**
 * @brief Alias for system call result.
 */
typedef struct cnor_syscall_result cnor_syscall_result_t;

#endif /* CNOR_SYSCALL_RESULT_H */
