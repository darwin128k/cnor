/**
 * @file
 * @brief Portable single-CPU preemption session.
 */
#ifndef CNOR_TASK_PREEMPT_SESSION_H
#define CNOR_TASK_PREEMPT_SESSION_H

#include "cnor/scheduler/quantum.h"
#include "cnor/irq/mask/backend.h"
#include "cnor/types/boolean.h"

struct cnor_preempt_task;

/**
 * @brief Bind a logical time slice to the task currently using the CPU.
 *
 * Access and mutation are serialized with normal interrupt delivery masked.
 */
struct cnor_preempt_session
{
    /**
     * @brief Borrowed architecture-specific IRQ mask operations.
     */
    const cnor_irq_mask_backend_t *mask;
    /**
     * @brief Event budget reset at each resume.
     */
    cnor_quantum_t quantum;
    /**
     * @brief Current task or NULL on the scheduler stack.
     */
    struct cnor_preempt_task *current;
    /**
     * @brief Unexpected suspension failure.
     */
    cnor_bool_t failed;
};
/**
 * @brief Alias for preemption session.
 */
typedef struct cnor_preempt_session cnor_preempt_session_t;

#endif /* CNOR_TASK_PREEMPT_SESSION_H */
