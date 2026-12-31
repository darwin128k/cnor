/**
 * @file
 * @brief Native ARM context preparation for the shared task lifecycle.
 */
#include "adapters/hardware/arm/task/context.h"
#include "adapters/hardware/arm/task/layout.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/addr/limits.h"
#include "lh/core/bool.h"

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
prepare(void *context, void *stack, lh_usize_t size, cnor_stack_bootstrap_fn_t bootstrap,
        void *argument)
{
    lh_uaddr_t base = (lh_uaddr_t)stack;
    if (!context || !stack || !bootstrap || size < CNOR_ARM_TASK_STACK_MIN ||
        size > LH_UADDR_T_MAX - base)
    {
        return lh_bool_false;
    }
    lh_uaddr_t top = (base + size) & ~(lh_uaddr_t)(CNOR_ARM_TASK_ALIGNMENT - 1u);
    if (top < base || top - base < CNOR_ARM_TASK_STACK_MIN)
    {
        return lh_bool_false;
    }
    cnor_arm_task_seed(context, top, bootstrap, argument);
    return lh_bool_true;
}

const cnor_stack_backend_t cnor_arm_stack_backend = {prepare, cnor_arm_context_switch};
