/**
 * @file
 * @brief Shared physical stack allocation for the target task tests.
 */
#include "targets/qemu/stack.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/numeric/fixed/limits.h"
#include "lh/core/size.h"
#include "lh/core/addr.h"
#include "lh/core/addr/limits.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_qemu_stack_acquire(cnor_physical_t *physical, cnor_qemu_stack_t *stack)
{
    lh_u64_t frame;
    if (!physical || !stack || !cnor_physical_allocate(physical, &frame))
    {
        return lh_bool_false;
    }
    lh_u64_t page_size = 1ull << physical->page_shift;
    if (page_size <= sizeof(lh_u32_t) || page_size > LH_UADDR_T_MAX ||
        frame > LH_UADDR_T_MAX - page_size)
    {
        (void)cnor_physical_release(physical, frame);
        return lh_bool_false;
    }
    *(volatile lh_u32_t *)(lh_uaddr_t)frame = CNOR_QEMU_TASK_GUARD;
    stack->frame = frame;
    stack->data = (void *)((lh_uaddr_t)frame + sizeof(lh_u32_t));
    stack->size = (lh_usize_t)page_size - sizeof(lh_u32_t);
    return lh_bool_true;
}

lh_bool_t
cnor_qemu_stack_release(cnor_physical_t *physical, const cnor_qemu_stack_t *stack)
{
    lh_bool_t intact = *(volatile lh_u32_t *)(lh_uaddr_t)stack->frame == CNOR_QEMU_TASK_GUARD;
    return cnor_physical_release(physical, stack->frame) && intact;
}
