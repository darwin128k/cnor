/**
 * @file
 * @brief Shared physical stack allocation for the target task tests.
 */
#include "targets/qemu/stack.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/address.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_qemu_stack_acquire(cnor_physical_t *physical, cnor_qemu_stack_t *stack)
{
    cnor_uint64_t frame;
    if (!physical || !stack || !cnor_physical_allocate(physical, &frame))
    {
        return CNOR_FALSE;
    }
    cnor_uint64_t page_size = CNOR_UINT64_C(1) << physical->page_shift;
    if (page_size <= sizeof(cnor_uint32_t) || page_size > CNOR_UINTPTR_MAX ||
        frame > CNOR_UINTPTR_MAX - page_size)
    {
        (void)cnor_physical_release(physical, frame);
        return CNOR_FALSE;
    }
    *(volatile cnor_uint32_t *)(cnor_uintptr_t)frame = CNOR_QEMU_TASK_GUARD;
    stack->frame = frame;
    stack->data = (void *)((cnor_uintptr_t)frame + sizeof(cnor_uint32_t));
    stack->size = (cnor_size_t)page_size - sizeof(cnor_uint32_t);
    return CNOR_TRUE;
}

cnor_bool_t
cnor_qemu_stack_release(cnor_physical_t *physical, const cnor_qemu_stack_t *stack)
{
    cnor_bool_t intact =
        *(volatile cnor_uint32_t *)(cnor_uintptr_t)stack->frame == CNOR_QEMU_TASK_GUARD;
    return cnor_physical_release(physical, stack->frame) && intact;
}
