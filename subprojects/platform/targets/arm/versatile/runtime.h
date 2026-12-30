/**
 * @file
 * @brief ARM native storage and binding for shared task probes.
 */
#ifndef CNOR_QEMU_ARM_RUNTIME_H
#define CNOR_QEMU_ARM_RUNTIME_H

#include "targets/qemu/runtime.h"
#include "adapters/hardware/arm/task/context.h"

/**
 * @brief Caller-owned ARM runtime test storage.
 */
struct cnor_qemu_arm_runtime
{
    /**
     * @brief Native task contexts reused after each completed probe.
     */
    cnor_arm_context_t tasks[CNOR_QEMU_TASK_COUNT];
    /**
     * @brief Native suspended caller contexts.
     */
    cnor_arm_context_t hosts[CNOR_QEMU_TASK_COUNT];
    /**
     * @brief Common probe binding.
     */
    cnor_qemu_runtime_t runtime;
};
/**
 * @brief Alias for ARM runtime test storage.
 */
typedef struct cnor_qemu_arm_runtime cnor_qemu_arm_runtime_t;

/**
 * @brief Bind shared task probes to native ARM operations.
 * @param[out] state Writable stable runtime storage.
 */
void
cnor_qemu_arm_runtime_init(cnor_qemu_arm_runtime_t *state);

#endif /* CNOR_QEMU_ARM_RUNTIME_H */
