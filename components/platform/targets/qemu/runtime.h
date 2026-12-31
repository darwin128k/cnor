/**
 * @file
 * @brief Borrowed native operations for the common QEMU task probes.
 */
#ifndef CNOR_QEMU_RUNTIME_H
#define CNOR_QEMU_RUNTIME_H

#include "targets/qemu/task.h"
#include "targets/qemu/preempt.h"
#include "cnor/irq/idle.h"

#if CNOR_QEMU_TASK_COUNT < 2u
#    error "The common wait and sleep probes require at least two contexts"

#endif /* CNOR_QEMU_TASK_COUNT < 2u */

/**
 * @brief Board-provided native operations and caller-owned contexts.
 */
struct cnor_qemu_runtime
{
    /**
     * @brief Native stack preparation and switch backend.
     */
    const cnor_stack_backend_t *stack;
    /**
     * @brief Native normal interrupt delivery controls.
     */
    const cnor_irq_mask_backend_t *mask;
    /**
     * @brief Attach a completed timer IRQ hook.
     */
    cnor_qemu_hook_attach_fn_t attach;
    /**
     * @brief Detach the completed timer IRQ hook.
     */
    cnor_qemu_hook_detach_fn_t detach;
    /**
     * @brief Native masked idle boundary.
     */
    cnor_irq_idle_fn_t idle;
    /**
     * @brief Borrowed native task context storage.
     */
    void *tasks[CNOR_QEMU_TASK_COUNT];
    /**
     * @brief Borrowed native caller context storage.
     */
    void *hosts[CNOR_QEMU_TASK_COUNT];
};
/**
 * @brief Alias for the common QEMU runtime binding.
 */
typedef struct cnor_qemu_runtime cnor_qemu_runtime_t;

#endif /* CNOR_QEMU_RUNTIME_H */
