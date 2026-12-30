/**
 * @file
 * @brief x86 native storage and binding for shared task probes.
 */
#ifndef CNOR_QEMU_X86_RUNTIME_H
#define CNOR_QEMU_X86_RUNTIME_H

#include "targets/qemu/runtime.h"
#include "adapters/hardware/x86/task/context.h"

/**
 * @brief Caller-owned x86 runtime test storage.
 */
struct cnor_qemu_x86_runtime
{
    /**
     * @brief Native task contexts reused after each completed probe.
     */
    cnor_x86_context_t tasks[CNOR_QEMU_TASK_COUNT];
    /**
     * @brief Native suspended caller contexts.
     */
    cnor_x86_context_t hosts[CNOR_QEMU_TASK_COUNT];
    /**
     * @brief Common probe binding.
     */
    cnor_qemu_runtime_t runtime;
};
/**
 * @brief Alias for x86 runtime test storage.
 */
typedef struct cnor_qemu_x86_runtime cnor_qemu_x86_runtime_t;

/**
 * @brief Bind shared task probes to native x86 operations.
 * @param[out] state Writable stable runtime storage.
 */
void
cnor_qemu_x86_runtime_init(cnor_qemu_x86_runtime_t *state);

#endif /* CNOR_QEMU_X86_RUNTIME_H */
