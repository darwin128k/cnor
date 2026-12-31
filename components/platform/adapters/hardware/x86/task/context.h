/**
 * @file
 * @brief Native cooperative stack context.
 */
#ifndef CNOR_X86_TASK_CONTEXT_H
#define CNOR_X86_TASK_CONTEXT_H

#include "cnor/task/stack/backend.h"
#include "cnor/types/address.h"

/**
 * @brief Saved stack pointer for one i386 C calling context.
 *
 * The stack stores the callee-saved registers and continuation address.
 */
struct cnor_x86_context
{
    /**
     * @brief Saved ESP; zero before first save for the host context.
     */
    cnor_uintptr_t stack;
};
/**
 * @brief Alias for native context.
 */
typedef struct cnor_x86_context cnor_x86_context_t;

/**
 * @brief Exchange two cooperative contexts at an ordinary C call boundary.
 * @param[out] from Writable context receiving the saved stack pointer.
 * @param[in] to Live suspended context to resume.
 *
 * The instruction returns later when another switch resumes from.
 * Requires the same address space, masked IRQs and integer C calling convention.
 */
void
cnor_x86_context_switch(void *from, const void *to);
/**
 * @brief Native x86 stack backend descriptor.
 */
extern const cnor_stack_backend_t cnor_x86_stack_backend;

/**
 * @brief Seed an initial native register frame below an aligned stack top.
 * @param[out] context Writable native context.
 * @param[in] stack_top Aligned exclusive end of the stack.
 * @param[in] bootstrap Required initial continuation.
 * @param[in,out] argument Borrowed continuation context.
 */
void
cnor_x86_task_seed(void *context, cnor_uintptr_t stack_top, cnor_stack_bootstrap_fn_t bootstrap,
                   void *argument);

#endif /* CNOR_X86_TASK_CONTEXT_H */
