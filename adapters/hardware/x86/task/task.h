/**
 * @file
 * @brief i386 execution backend for stackful tasks.
 */
#ifndef CNOR_X86_TASK_H
#define CNOR_X86_TASK_H
#include <stddef.h>
#include "adapters/hardware/x86/task/state.h"

/**
 * @brief Native x86 stack backend descriptor.
 */
extern const cnor_stack_backend_t cnor_x86_stack_backend;

/**
 * @brief Prepare a new task using caller-owned native and stack storage.
 * @param[out] task Stable writable native task state.
 * @param[in,out] stack Low address of writable stack storage.
 * @param[in] size Stack extent in bytes.
 * @param[in] entry Required portable task entry.
 * @param[in,out] argument Borrowed task argument.
 * @return true on successful preparation, false otherwise.
 */
bool
cnor_x86_task_init(cnor_x86_task_t *task, void *stack, size_t size, cnor_task_entry_fn_t entry,
                   void *argument);

/**
 * @brief Seed an initial native register frame below an aligned stack top.
 * @param[out] context Writable native context.
 * @param[in] stack_top Aligned exclusive end of the stack.
 * @param[in] bootstrap Required initial continuation.
 * @param[in,out] argument Borrowed continuation context.
 */
void
cnor_x86_task_seed(void *context, uintptr_t stack_top, cnor_stack_bootstrap_fn_t bootstrap,
                   void *argument);
#endif
