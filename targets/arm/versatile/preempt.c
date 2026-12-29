/**
 * @file
 * @brief Bind the common preemption probe to native ARM operations.
 */
#include "targets/arm/versatile/preempt.h"
#include "targets/qemu/preempt.h"
#include "targets/qemu/task.h"
#include "adapters/hardware/arm/task/context.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "adapters/hardware/arm/pl190/pl190.h"

bool
cnor_versatile_preempt_test(cnor_physical_t *physical)
{
    cnor_arm_context_t task_storage[CNOR_QEMU_TASK_COUNT];
    cnor_arm_context_t host_storage[CNOR_QEMU_TASK_COUNT];
    void *tasks[CNOR_QEMU_TASK_COUNT];
    void *hosts[CNOR_QEMU_TASK_COUNT];
    for (size_t i = 0; i < CNOR_QEMU_TASK_COUNT; ++i)
    {
        tasks[i] = &task_storage[i];
        hosts[i] = &host_storage[i];
    }
    return cnor_qemu_preempt_probe(physical, &cnor_arm_stack_backend, &cnor_arm_irq_mask_backend,
                                   tasks, hosts, cnor_pl190_post_attach, cnor_pl190_post_detach);
}
