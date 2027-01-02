/**
 * @file native.h
 * @brief Board-independent view of the selected native task context storage.
 */
#ifndef CNOR_QEMU_MODULE_TASK_NATIVE_H
#define CNOR_QEMU_MODULE_TASK_NATIVE_H

#include "cnor/task/stack/backend.h"
#include "lh/core/size.h"

/**
 * @brief Exclusive native contexts for one module task and its caller.
 */
struct cnor_qemu_module_task_native
{
    /**
     * @brief Native context backend selected by the target build.
     */
    const cnor_stack_backend_t *backend;
    /**
     * @brief Stable writable task context.
     */
    void *task;
    /**
     * @brief Distinct writable resident caller context.
     */
    void *host;
    /**
     * @brief Size of either context in bytes, used for retirement.
     */
    lh_usize_t size;
};

/**
 * @typedef cnor_qemu_module_task_native_t
 * @brief Borrowed native context storage and operations.
 */
typedef struct cnor_qemu_module_task_native cnor_qemu_module_task_native_t;

/**
 * @brief Obtain the target's exclusive module task context storage.
 * @return Stable native binding, used only between scheduler intervals.
 */
const cnor_qemu_module_task_native_t *
cnor_qemu_module_task_native(void);

#endif /* CNOR_QEMU_MODULE_TASK_NATIVE_H */
