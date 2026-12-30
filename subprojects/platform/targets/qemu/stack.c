/**
 * @file
 * @brief Shared physical stack allocation for the target task tests.
 */
#include "targets/qemu/stack.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

bool
cnor_qemu_stack_acquire(cnor_physical_t *physical, cnor_qemu_stack_t *stack)
{
    uint64_t frame;
    if (!physical || !stack || !cnor_physical_allocate(physical, &frame))
    {
        return false;
    }
    uint64_t page_size = UINT64_C(1) << physical->page_shift;
    if (page_size <= sizeof(uint32_t) || page_size > UINTPTR_MAX || frame > UINTPTR_MAX - page_size)
    {
        (void)cnor_physical_release(physical, frame);
        return false;
    }
    *(volatile uint32_t *)(uintptr_t)frame = CNOR_QEMU_TASK_GUARD;
    stack->frame = frame;
    stack->data = (void *)((uintptr_t)frame + sizeof(uint32_t));
    stack->size = (size_t)page_size - sizeof(uint32_t);
    return true;
}

bool
cnor_qemu_stack_release(cnor_physical_t *physical, const cnor_qemu_stack_t *stack)
{
    bool intact = *(volatile uint32_t *)(uintptr_t)stack->frame == CNOR_QEMU_TASK_GUARD;
    return cnor_physical_release(physical, stack->frame) && intact;
}
