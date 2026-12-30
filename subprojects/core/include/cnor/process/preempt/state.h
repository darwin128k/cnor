/**
 * @file
 * @brief Optional user process time-slice binding.
 */
#ifndef CNOR_PROCESS_PREEMPT_STATE_H
#define CNOR_PROCESS_PREEMPT_STATE_H

#include "cnor/process/task.h"
#include "cnor/scheduler/quantum.h"
#include "cnor/types/size.h"

/**
 * @brief Process task composed with the independent timer-budget mechanism.
 */
struct cnor_process_preempt
{
    /**
     * @brief Scheduled user continuation.
     */
    cnor_process_task_t task;
    /**
     * @brief Private copy of the immutable image with its timer policy bound.
     */
    cnor_process_image_t image;
    /**
     * @brief Logical ticks per execution interval.
     */
    cnor_quantum_t quantum;
    /**
     * @brief Saturating count of hardware preemption decisions.
     */
    cnor_size_t preemptions;
};
/**
 * @brief Alias for a preemptible process task.
 */
typedef struct cnor_process_preempt cnor_process_preempt_t;

#endif /* CNOR_PROCESS_PREEMPT_STATE_H */
