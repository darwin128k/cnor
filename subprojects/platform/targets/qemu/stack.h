/**
 * @file
 * @brief Target-owned guarded physical page used for a task stack.
 */
#ifndef CNOR_QEMU_STACK_H
#define CNOR_QEMU_STACK_H

#include "cnor/memory/physical.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Pattern placed at each task stack's low boundary.
 */
#ifndef CNOR_QEMU_TASK_GUARD
#    define CNOR_QEMU_TASK_GUARD 0xC0A57AC5u

#endif /* CNOR_QEMU_TASK_GUARD */

/**
 * @brief Stack backed by an allocated identity-addressable physical page.
 */
struct cnor_qemu_stack
{
    /**
     * @brief Owned page base.
     */
    cnor_uint64_t frame;
    /**
     * @brief Usable stack storage, excluding the low-boundary canary word.
     */
    void *data;
    /**
     * @brief Usable extent in bytes.
     */
    cnor_size_t size;
};
/**
 * @brief Alias for a guarded target stack.
 */
typedef struct cnor_qemu_stack cnor_qemu_stack_t;

/**
 * @brief Allocate one physical page and initialize its low-boundary canary.
 * @param[in,out] physical Initialized allocator.
 * @param[out] stack Writable stack descriptor.
 * @return true on allocation, false otherwise.
 */
cnor_bool_t
cnor_qemu_stack_acquire(cnor_physical_t *physical, cnor_qemu_stack_t *stack);

/**
 * @brief Verify the canary and release a stack no longer in use.
 * @param[in,out] physical Allocator that owns the frame.
 * @param[in] stack Descriptor of an inactive acquired stack.
 * @return true if guard and release succeeded.
 */
cnor_bool_t
cnor_qemu_stack_release(cnor_physical_t *physical, const cnor_qemu_stack_t *stack);

#endif /* CNOR_QEMU_STACK_H */
