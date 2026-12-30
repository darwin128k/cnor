/**
 * @file
 * @brief Bind the common QEMU runtime to x86 hardware adapters.
 */
#include "targets/x86/multiboot/runtime.h"
#include "adapters/hardware/x86/irq/pic.h"
#include "adapters/hardware/x86/interrupt/mask.h"
#include "cnor/types/size.h"

void
cnor_qemu_x86_runtime_init(cnor_qemu_x86_runtime_t *state)
{
    state->runtime.stack = &cnor_x86_stack_backend;
    state->runtime.mask = &cnor_x86_irq_mask_backend;
    state->runtime.attach = cnor_x86_pic_post_attach;
    state->runtime.detach = cnor_x86_pic_post_detach;
    state->runtime.idle = cnor_x86_irq_wait;
    for (cnor_size_t i = 0; i < CNOR_QEMU_TASK_COUNT; ++i)
    {
        state->runtime.tasks[i] = &state->tasks[i];
        state->runtime.hosts[i] = &state->hosts[i];
    }
}
