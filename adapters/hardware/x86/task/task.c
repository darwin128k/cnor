/**
 * @file
 * @brief Native x86 stack preparation for the shared execution lifecycle.
 */
#include "adapters/hardware/x86/task/task.h"
#include "adapters/hardware/x86/task/layout.h"
#include "cnor/task/stack.h"

/**
 * @brief Validate and seed a native initial stack.
 * @param[out] context Writable x86 context.
 * @param[in,out] stack Low address of stack storage.
 * @param[in] size Stack extent in bytes.
 * @param[in] bootstrap Initial continuation.
 * @param[in,out] argument Borrowed continuation context.
 * @return true on success, false for invalid storage.
 */
static bool
prepare(void *context, void *stack, size_t size, cnor_stack_bootstrap_fn_t bootstrap,
        void *argument)
{
    uintptr_t base = (uintptr_t)stack;
    if (!context || !stack || !bootstrap || size < CNOR_X86_TASK_STACK_MIN ||
        size > UINTPTR_MAX - base)
    {
        return false;
    }
    uintptr_t top = (base + size) & ~(uintptr_t)(CNOR_X86_TASK_ALIGNMENT - 1u);
    if (top < base || top - base < CNOR_X86_TASK_STACK_MIN)
    {
        return false;
    }
    cnor_x86_task_seed(context, top, bootstrap, argument);
    return true;
}

const cnor_stack_backend_t cnor_x86_stack_backend = {prepare, cnor_x86_context_switch};

bool
cnor_x86_task_init(cnor_x86_task_t *task, void *stack, size_t size, cnor_task_entry_fn_t entry,
                   void *argument)
{
    if (!task)
    {
        return false;
    }
    task->host.stack = 0;
    return cnor_stack_task_init(&task->execution, &cnor_x86_stack_backend, &task->task, &task->host,
                                stack, size, entry, argument);
}
