/**
 * @file
 * @brief Bind the common preemption probe to native x86 operations.
 */
#include "targets/x86/multiboot/preempt.h"
#include "targets/qemu/preempt.h"
#include "targets/qemu/task.h"
#include "adapters/hardware/x86/task/context.h"
#include "adapters/hardware/x86/interrupt/mask.h"
#include "adapters/hardware/x86/irq/pic.h"

bool
cnor_qemu_preempt_test(cnor_physical_t *physical)
{
    cnor_x86_context_t task_storage[CNOR_QEMU_TASK_COUNT];
    cnor_x86_context_t host_storage[CNOR_QEMU_TASK_COUNT];
    void *tasks[CNOR_QEMU_TASK_COUNT];
    void *hosts[CNOR_QEMU_TASK_COUNT];
    for (size_t i = 0; i < CNOR_QEMU_TASK_COUNT; ++i)
    {
        tasks[i] = &task_storage[i];
        hosts[i] = &host_storage[i];
    }
    return cnor_qemu_preempt_probe(physical, &cnor_x86_stack_backend, &cnor_x86_irq_mask_backend,
                                   tasks, hosts, cnor_x86_pic_post_attach,
                                   cnor_x86_pic_post_detach);
}
