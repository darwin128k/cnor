/**
 * @file
 * @brief Initial native stack continuation.
 */
#ifndef CNOR_TASK_STACK_BOOTSTRAP_H
#define CNOR_TASK_STACK_BOOTSTRAP_H

/**
 * @brief Begin execution when a prepared native stack is first resumed.
 * @param[in,out] context Stable borrowed bootstrap context.
 *
 * The native trampoline must stop if this continuation ever returns.
 */
typedef void (*cnor_stack_bootstrap_fn_t)(void *context);

#endif /* CNOR_TASK_STACK_BOOTSTRAP_H */
