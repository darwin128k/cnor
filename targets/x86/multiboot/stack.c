/**
 * @file
 * @brief Shared physical stack allocation for the target task tests.
 */
#include "targets/x86/multiboot/stack.h"
#include "targets/x86/multiboot/layout.h"

bool
cnor_qemu_stack_acquire(cnor_physical_t *physical, cnor_qemu_stack_t *stack)
{
    uint64_t frame;
    if (!stack || !cnor_physical_allocate(physical, &frame))
    {
        return false;
    }
    if (frame > UINTPTR_MAX - CNOR_QEMU_PAGE_SIZE)
    {
        (void)cnor_physical_release(physical, frame);
        return false;
    }
    *(volatile uint32_t *)(uintptr_t)frame = CNOR_QEMU_TASK_GUARD;
    stack->frame = frame;
    stack->data = (void *)((uintptr_t)frame + sizeof(uint32_t));
    stack->size = CNOR_QEMU_PAGE_SIZE - sizeof(uint32_t);
    return true;
}

bool
cnor_qemu_stack_release(cnor_physical_t *physical, const cnor_qemu_stack_t *stack)
{
    bool intact = *(volatile uint32_t *)(uintptr_t)stack->frame == CNOR_QEMU_TASK_GUARD;
    return cnor_physical_release(physical, stack->frame) && intact;
}
