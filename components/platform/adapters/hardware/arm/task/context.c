/**
 * @file
 * @brief Native ARM context preparation for the shared task lifecycle.
 */
#include "adapters/hardware/arm/task/context.h"
#include "adapters/hardware/arm/task/layout.h"
#include "lh/size/types.h"
#include "lh/address/types.h"
#include "lh/address/limits.h"
#include "lh/types/boolean.h"

/**
 * @brief Validate and seed an initial AAPCS stack.
 * @param[out] context Writable ARM native context.
 * @param[in,out] stack Low address of writable stack storage.
 * @param[in] size Stack extent in bytes.
 * @param[in] bootstrap Initial continuation.
 * @param[in,out] argument Borrowed continuation context.
 * @return true on success, false for invalid storage.
 */
static lh_bool_t
prepare(void *context, void *stack, lh_size_t size, cnor_stack_bootstrap_fn_t bootstrap,
        void *argument)
{
    lh_uintptr_t base = (lh_uintptr_t)stack;
    if (!context || !stack || !bootstrap || size < CNOR_ARM_TASK_STACK_MIN ||
        size > LH_UINTPTR_MAX - base)
    {
        return LH_FALSE;
    }
    lh_uintptr_t top = (base + size) & ~(lh_uintptr_t)(CNOR_ARM_TASK_ALIGNMENT - 1u);
    if (top < base || top - base < CNOR_ARM_TASK_STACK_MIN)
    {
        return LH_FALSE;
    }
    cnor_arm_task_seed(context, top, bootstrap, argument);
    return LH_TRUE;
}

const cnor_stack_backend_t cnor_arm_stack_backend = {prepare, cnor_arm_context_switch};
