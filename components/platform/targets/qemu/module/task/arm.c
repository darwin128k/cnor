/**
 * @file arm.c
 * @brief Bind the module task proof to the existing arm context backend.
 */
#include "targets/qemu/module/task/native.h"
#include "adapters/hardware/arm/task/context.h"

const cnor_qemu_module_task_native_t *
cnor_qemu_module_task_native(void)
{
    static cnor_arm_context_t task;
    static cnor_arm_context_t host;
    static const cnor_qemu_module_task_native_t binding = {&cnor_arm_stack_backend, &task, &host,
                                                           sizeof(task)};
    return &binding;
}
