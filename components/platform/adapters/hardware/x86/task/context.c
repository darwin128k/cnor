/**
 * @file
 * @brief Native x86 stack preparation for the shared execution lifecycle.
 */
#include "adapters/hardware/x86/task/context.h"
#include "adapters/hardware/x86/task/layout.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

/**
 * @brief Validate and seed a native initial stack.
 * @param[out] context Writable x86 context.
 * @param[in,out] stack Low address of stack storage.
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
    if (!context || !stack || !bootstrap || size < CNOR_X86_TASK_STACK_MIN ||
        size > CNOR_UINTPTR_MAX - base)
    {
        return CNOR_FALSE;
    }
    cnor_uintptr_t top = (base + size) & ~(cnor_uintptr_t)(CNOR_X86_TASK_ALIGNMENT - 1u);
    if (top < base || top - base < CNOR_X86_TASK_STACK_MIN)
    {
        return CNOR_FALSE;
    }
    cnor_x86_task_seed(context, top, bootstrap, argument);
    return CNOR_TRUE;
}

const cnor_stack_backend_t cnor_x86_stack_backend = {prepare, cnor_x86_context_switch};
