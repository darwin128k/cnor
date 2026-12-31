/**
 * @file
 * @brief Native x86 stack preparation for the shared execution lifecycle.
 */
#include "adapters/hardware/x86/task/context.h"
#include "adapters/hardware/x86/task/layout.h"
#include "lh/size/types.h"
#include "lh/address/types.h"
#include "lh/address/limits.h"
#include "lh/types/boolean.h"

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
prepare(void *context, void *stack, lh_size_t size, cnor_stack_bootstrap_fn_t bootstrap,
        void *argument)
{
    lh_uintptr_t base = (lh_uintptr_t)stack;
    if (!context || !stack || !bootstrap || size < CNOR_X86_TASK_STACK_MIN ||
        size > LH_UINTPTR_MAX - base)
    {
        return LH_FALSE;
    }
    lh_uintptr_t top = (base + size) & ~(lh_uintptr_t)(CNOR_X86_TASK_ALIGNMENT - 1u);
    if (top < base || top - base < CNOR_X86_TASK_STACK_MIN)
    {
        return LH_FALSE;
    }
    cnor_x86_task_seed(context, top, bootstrap, argument);
    return LH_TRUE;
}

const cnor_stack_backend_t cnor_x86_stack_backend = {prepare, cnor_x86_context_switch};
