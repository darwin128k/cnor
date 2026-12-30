/**
 * @file
 * @brief Native ARM context preparation for the shared task lifecycle.
 */
#include "adapters/hardware/arm/task/context.h"
#include "adapters/hardware/arm/task/layout.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Validate and seed an initial AAPCS stack.
 * @param[out] context Writable ARM native context.
 * @param[in,out] stack Low address of writable stack storage.
 * @param[in] size Stack extent in bytes.
 * @param[in] bootstrap Initial continuation.
 * @param[in,out] argument Borrowed continuation context.
 * @return true on success, false for invalid storage.
 */
static cnor_bool_t
prepare(void *context, void *stack, cnor_size_t size, cnor_stack_bootstrap_fn_t bootstrap,
        void *argument)
{
    cnor_uintptr_t base = (cnor_uintptr_t)stack;
    if (!context || !stack || !bootstrap || size < CNOR_ARM_TASK_STACK_MIN ||
        size > CNOR_UINTPTR_MAX - base)
    {
        return CNOR_FALSE;
    }
    cnor_uintptr_t top = (base + size) & ~(cnor_uintptr_t)(CNOR_ARM_TASK_ALIGNMENT - 1u);
    if (top < base || top - base < CNOR_ARM_TASK_STACK_MIN)
    {
        return CNOR_FALSE;
    }
    cnor_arm_task_seed(context, top, bootstrap, argument);
    return CNOR_TRUE;
}

const cnor_stack_backend_t cnor_arm_stack_backend = {prepare, cnor_arm_context_switch};
