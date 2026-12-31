/**
 * @file
 * @brief Native cooperative context switch operation.
 */
#ifndef CNOR_TASK_STACK_SWITCH_H
#define CNOR_TASK_STACK_SWITCH_H

/**
 * @brief Save the current native context and restore a suspended context.
 * @param[out] from Writable native context.
 * @param[in] to Live suspended native context.
 *
 * Returns later when another switch restores from. The caller serializes
 * transitions and meets the native backend's ABI and IRQ requirements.
 */
typedef void (*cnor_stack_switch_fn_t)(void *from, const void *to);

#endif /* CNOR_TASK_STACK_SWITCH_H */
