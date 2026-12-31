/**
 * @file
 * @brief Bind shared QEMU runtime to ARM hardware adapters.
 */
#include "targets/arm/versatile/runtime.h"
#include "adapters/hardware/arm/interrupt/entry.h"
#include "adapters/hardware/arm/pl190/pl190.h"
#include "cnor/types/size.h"

void
cnor_qemu_arm_runtime_init(cnor_qemu_arm_runtime_t *state)
{
    state->runtime.stack = &cnor_arm_stack_backend;
    state->runtime.mask = &cnor_arm_irq_mask_backend;
    state->runtime.attach = cnor_pl190_post_attach;
    state->runtime.detach = cnor_pl190_post_detach;
    state->runtime.idle = cnor_arm_irq_wait;
    for (cnor_size_t i = 0; i < CNOR_QEMU_TASK_COUNT; ++i)
    {
        state->runtime.tasks[i] = &state->tasks[i];
        state->runtime.hosts[i] = &state->hosts[i];
    }
}
