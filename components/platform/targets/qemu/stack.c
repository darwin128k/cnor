/**
 * @file
 * @brief Shared physical stack allocation for the target task tests.
 */
#include "targets/qemu/stack.h"
#include "lh/numeric/fixed/types.h"
#include "lh/numeric/fixed/limits.h"
#include "lh/size/types.h"
#include "lh/address/types.h"
#include "lh/address/limits.h"
#include "lh/types/boolean.h"

lh_bool_t
cnor_qemu_stack_acquire(cnor_physical_t *physical, cnor_qemu_stack_t *stack)
{
    lh_uint64_t frame;
    if (!physical || !stack || !cnor_physical_allocate(physical, &frame))
    {
        return LH_FALSE;
    }
    lh_uint64_t page_size = LH_UINT64_C(1) << physical->page_shift;
    if (page_size <= sizeof(lh_uint32_t) || page_size > LH_UINTPTR_MAX ||
        frame > LH_UINTPTR_MAX - page_size)
    {
        (void)cnor_physical_release(physical, frame);
        return LH_FALSE;
    }
    *(volatile lh_uint32_t *)(lh_uintptr_t)frame = CNOR_QEMU_TASK_GUARD;
    stack->frame = frame;
    stack->data = (void *)((lh_uintptr_t)frame + sizeof(lh_uint32_t));
    stack->size = (lh_size_t)page_size - sizeof(lh_uint32_t);
    return LH_TRUE;
}

lh_bool_t
cnor_qemu_stack_release(cnor_physical_t *physical, const cnor_qemu_stack_t *stack)
{
    lh_bool_t intact = *(volatile lh_uint32_t *)(lh_uintptr_t)stack->frame == CNOR_QEMU_TASK_GUARD;
    return cnor_physical_release(physical, stack->frame) && intact;
}
