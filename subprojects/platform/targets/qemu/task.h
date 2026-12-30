/**
 * @file
 * @brief Common bare-metal stackful scheduler proof for different CPUs.
 */
#ifndef CNOR_QEMU_TASK_PROBE_H
#define CNOR_QEMU_TASK_PROBE_H

#include "cnor/memory/physical.h"
#include "cnor/task/stack/backend.h"
#include "cnor/types/boolean.h"

/**
 * @brief Number of tasks in the cooperative demonstration.
 */
#ifndef CNOR_QEMU_TASK_COUNT
#    define CNOR_QEMU_TASK_COUNT 2u

#endif /* CNOR_QEMU_TASK_COUNT */

/**
 * @brief Number of intervals executed by each demonstration task.
 */
#ifndef CNOR_QEMU_TASK_INTERVALS
#    define CNOR_QEMU_TASK_INTERVALS 3u

#endif /* CNOR_QEMU_TASK_INTERVALS */

/**
 * @brief Total expected scheduling intervals.
 */
#ifndef CNOR_QEMU_TASK_EVENTS
#    define CNOR_QEMU_TASK_EVENTS (CNOR_QEMU_TASK_COUNT * CNOR_QEMU_TASK_INTERVALS)

#endif /* CNOR_QEMU_TASK_EVENTS */

/**
 * @brief Run the same round-robin task proof using caller-selected native contexts.
 * @param[in,out] physical Initialized allocator of identity-accessible stack pages.
 * @param[in] backend Borrowed native context operations.
 * @param[in,out] task_contexts Array of native task context pointers.
 * @param[in,out] host_contexts Array of corresponding native caller context pointers.
 * @return true if local stack state survives and all tasks finish in order.
 *
 * Both arrays contain CNOR_QEMU_TASK_COUNT distinct writable contexts.
 * Caller satisfies the backend's ABI and IRQ masking requirements.
 */
cnor_bool_t
cnor_qemu_task_probe(cnor_physical_t *physical, const cnor_stack_backend_t *backend,
                     void *const *task_contexts, void *const *host_contexts);

#endif /* CNOR_QEMU_TASK_PROBE_H */
