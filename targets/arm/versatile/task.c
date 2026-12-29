/**
 * @file
 * @brief Bind the common task probe to native ARM context storage.
 */
#include "targets/arm/versatile/task.h"
#include "targets/qemu/task.h"
#include "adapters/hardware/arm/task/context.h"

bool
cnor_versatile_task_test(cnor_physical_t *physical)
{
    cnor_arm_context_t native_tasks[CNOR_QEMU_TASK_COUNT];
    cnor_arm_context_t native_hosts[CNOR_QEMU_TASK_COUNT];
    void *tasks[CNOR_QEMU_TASK_COUNT];
    void *hosts[CNOR_QEMU_TASK_COUNT];
    for (size_t i = 0; i < CNOR_QEMU_TASK_COUNT; ++i)
    {
        tasks[i] = &native_tasks[i];
        hosts[i] = &native_hosts[i];
    }
    return cnor_qemu_task_probe(physical, &cnor_arm_stack_backend, tasks, hosts);
}
