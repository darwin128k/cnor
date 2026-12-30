/**
 * @file
 * @brief ARM926 saved AAPCS integer context.
 */
#ifndef CNOR_ARM_TASK_CONTEXT_H
#define CNOR_ARM_TASK_CONTEXT_H

#include "cnor/task/stack/backend.h"
#include "cnor/types/address.h"

/**
 * @brief Saved native stack pointer containing r4-r11 and LR.
 */
struct cnor_arm_context
{
    /**
     * @brief Saved SP.
     */
    cnor_uintptr_t stack;
};
/**
 * @brief Alias for ARM native context.
 */
typedef struct cnor_arm_context cnor_arm_context_t;

/**
 * @brief Native ARM stack backend descriptor.
 */
extern const cnor_stack_backend_t cnor_arm_stack_backend;

/**
 * @brief Exchange two native contexts at an ordinary AAPCS call boundary.
 * @param[out] from Writable ARM native context receiving SP.
 * @param[in] to Live suspended ARM native context.
 *
 * Requires the same supervisor mode, address space and masked IRQs.
 */
void
cnor_arm_context_switch(void *from, const void *to);

/**
 * @brief Seed an initial AAPCS register frame below an aligned stack top.
 * @param[out] context Writable native context.
 * @param[in] stack_top Aligned exclusive end of the stack.
 * @param[in] bootstrap Required initial continuation.
 * @param[in,out] argument Borrowed continuation context.
 */
void
cnor_arm_task_seed(void *context, cnor_uintptr_t stack_top, cnor_stack_bootstrap_fn_t bootstrap,
                   void *argument);

#endif /* CNOR_ARM_TASK_CONTEXT_H */
