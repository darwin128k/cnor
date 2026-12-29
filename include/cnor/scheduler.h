/**
 * @file
 * @brief Platform-independent round-robin scheduling of task execution intervals.
 */
#ifndef CNOR_SCHEDULER_H
#define CNOR_SCHEDULER_H
#include "cnor/scheduler/state.h"
#include "cnor/scheduler/result.h"

/**
 * @brief Initialize an empty scheduler without allocating storage.
 * @param[out] scheduler Writable scheduler.
 * @param[out] slots Writable array of registration slots.
 * @param[in] capacity Nonzero number of slots.
 * @return true for valid input, false otherwise.
 */
bool
cnor_scheduler_init(cnor_scheduler_t *scheduler, cnor_task_slot_t *slots, size_t capacity);

/**
 * @brief Append a runnable task while no callback is executing.
 * @param[in,out] scheduler Initialized scheduler.
 * @param[in] resume Required execution operation.
 * @param[in,out] context Borrowed execution state.
 * @return true if added, false for duplicate binding, busy state or exhausted storage.
 *
 * A binding is identified by its callback and context. Slots remain registered
 * after completion or failure until the scheduler is discarded.
 */
bool
cnor_scheduler_add(cnor_scheduler_t *scheduler, cnor_task_resume_fn_t resume, void *context);

/**
 * @brief Select and run exactly one ready task in round-robin order.
 * @param[in,out] scheduler Initialized scheduler, serialized by caller.
 * @return Progress, idle when no ready task remains, or failure.
 *
 * The task backend returns to this call only after suspension or ending.
 * Failed and finished slots are skipped; a failure does not remove other tasks.
 */
cnor_scheduler_result_t
cnor_scheduler_step(cnor_scheduler_t *scheduler);
#endif
