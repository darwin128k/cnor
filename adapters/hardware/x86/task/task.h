/**
 * @file
 * @brief i386 execution backend for stackful cooperative tasks.
 */
#ifndef CNOR_X86_TASK_H
#define CNOR_X86_TASK_H
#include <stddef.h>
#include "adapters/hardware/x86/task/state.h"

/**
 * @brief Prepare a new task on a caller-owned writable stack.
 * @param[out] task Native task state, kept live at the same address until completion.
 * @param[in,out] stack Low address of writable stack storage, disjoint from live state.
 * @param[in] size Stack extent in bytes.
 * @param[in] entry Required portable task entry.
 * @param[in,out] argument Borrowed task argument.
 * @return true on valid input and bootstrap initialization, false otherwise.
 *
 * Do not initialize a suspended or executing task. The caller chooses sufficient
 * stack storage and keeps the address space and stack accessible.
 */
bool
cnor_x86_task_init(cnor_x86_task_t *task, void *stack, size_t size, cnor_task_entry_fn_t entry,
                   void *argument);

/**
 * @brief Resume an initialized task until it yields or returns.
 * @param[in,out] context Native task state.
 * @return Yielded, finished, or error.
 *
 * Requires masked interrupts and the same address space on one CPU.
 */
cnor_task_result_t
cnor_x86_task_resume(void *context);

/**
 * @brief Suspend an executing task with an explicit resumable outcome.
 * @param[in,out] task Current initialized native task.
 * @param[in] result YIELDED or BLOCKED.
 * @return true when later resumed, false for invalid state.
 *
 * Requires masked interrupts. A blocked task may only resume after its
 * scheduler authorizes delivery.
 */
bool
cnor_x86_task_suspend(cnor_x86_task_t *task, cnor_task_result_t result);

/**
 * @brief Native trampoline target which invokes the portable task entry.
 * @param[in,out] task Initialized current task.
 *
 * Transfers control back to the caller on completion. Never resumes normally.
 */
void
cnor_x86_task_bootstrap(cnor_x86_task_t *task);

/**
 * @brief Seed the initial native register frame below an aligned stack top.
 * @param[out] context Writable task context.
 * @param[in] stack_top Aligned exclusive stack end.
 * @param[in,out] task Stable task object passed to the trampoline.
 */
void
cnor_x86_task_seed(cnor_x86_context_t *context, uintptr_t stack_top, cnor_x86_task_t *task);
#endif
