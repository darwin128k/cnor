/**
 * @file work.h
 * @brief State shared with the independently loaded stackful task.
 */
#ifndef CNOR_QEMU_MODULE_TASK_WORK_H
#define CNOR_QEMU_MODULE_TASK_WORK_H

#include "cnor/task/entry.h"
#include "lh/core/addr.h"

/**
 * @brief Caller-owned observations from the native module's stackful entry.
 */
struct cnor_qemu_module_task_work
{
    /**
     * @brief Entry installed by module start and cleared by module stop.
     */
    cnor_task_entry_fn_t entry;
    /**
     * @brief Address of the local value in the suspended task frame.
     */
    lh_uaddr_t local;
    /**
     * @brief Completed intervals of the stackful entry.
     */
    unsigned intervals;
};

/**
 * @typedef cnor_qemu_module_task_work_t
 * @brief Observations from a native module task.
 */
typedef struct cnor_qemu_module_task_work cnor_qemu_module_task_work_t;

#endif /* CNOR_QEMU_MODULE_TASK_WORK_H */
