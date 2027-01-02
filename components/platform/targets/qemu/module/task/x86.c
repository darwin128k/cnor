/**
 * @file x86.c
 * @brief Bind the module task proof to the existing x86 context backend.
 */
#include "targets/qemu/module/task/native.h"
#include "adapters/hardware/x86/task/context.h"

const cnor_qemu_module_task_native_t *
cnor_qemu_module_task_native(void)
{
    static cnor_x86_context_t task;
    static cnor_x86_context_t host;
    static const cnor_qemu_module_task_native_t binding = {&cnor_x86_stack_backend, &task, &host,
                                                           sizeof(task)};
    return &binding;
}
