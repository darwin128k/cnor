/**
 * @file
 * @brief Native x86 stack preparation for the shared execution lifecycle.
 */
#include "adapters/hardware/x86/task/context.h"
#include "adapters/hardware/x86/task/layout.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/addr/limits.h"
#include "lh/core/bool.h"

/**
 * @brief Validate and seed a native initial stack.
 * @param[out] context Writable x86 context.
 * @param[in,out] stack Low address of stack storage.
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
    if (!context || !stack || !bootstrap || size < CNOR_X86_TASK_STACK_MIN ||
        size > LH_UADDR_T_MAX - base)
    {
        return lh_bool_false;
    }
    lh_uaddr_t top = (base + size) & ~(lh_uaddr_t)(CNOR_X86_TASK_ALIGNMENT - 1u);
    if (top < base || top - base < CNOR_X86_TASK_STACK_MIN)
    {
        return lh_bool_false;
    }
    cnor_x86_task_seed(context, top, bootstrap, argument);
    return lh_bool_true;
}

const cnor_stack_backend_t cnor_x86_stack_backend = {prepare, cnor_x86_context_switch};
