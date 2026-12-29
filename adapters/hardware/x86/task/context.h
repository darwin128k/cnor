/**
 * @file
 * @brief Native cooperative stack context.
 */
#ifndef CNOR_X86_TASK_CONTEXT_H
#define CNOR_X86_TASK_CONTEXT_H
#include <stdint.h>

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
    uintptr_t stack;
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
cnor_x86_context_switch(cnor_x86_context_t *from, const cnor_x86_context_t *to);
#endif
