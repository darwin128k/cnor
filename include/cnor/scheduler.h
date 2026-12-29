/**
 * @file
 * @brief Platform-independent round-robin scheduling of task execution intervals.
 */
#ifndef CNOR_SCHEDULER_H
#define CNOR_SCHEDULER_H
#include "cnor/scheduler/state.h"
#include "cnor/scheduler/result.h"
#include "cnor/scheduler/wait.h"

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
 * @return Progress, waiting if all remaining tasks are blocked, idle if none remain, or failure.
 *
 * The task backend returns to this call only after suspension or ending.
 * Failed and finished slots are skipped; a failure does not remove other tasks.
 */
cnor_scheduler_result_t
cnor_scheduler_step(cnor_scheduler_t *scheduler);
/**
 * @brief Consume a pending event or register the currently running task as waiting.
 * @param[in,out] scheduler Initialized scheduler executing its current task.
 * @param[in,out] event Initialized event belonging only to this scheduler while used.
 * @return READY if delivered immediately, BLOCKED if suspension is required, ERROR otherwise.
 *
 * Caller must serialize the check, registration and backend suspension as one
 * transition. After BLOCKED the backend must return CNOR_TASK_BLOCKED.
 * The event remains live until every waiter has been woken or abandoned.
 */
cnor_scheduler_wait_result_t
cnor_scheduler_wait(cnor_scheduler_t *scheduler, cnor_event_t *event);

/**
 * @brief Wake one waiting task or save one pending notification.
 * @param[in,out] scheduler Initialized scheduler, serialized by caller.
 * @param[in,out] event Initialized event belonging to this scheduler.
 * @return true when a notification is delivered or remembered; false for NULL input.
 *
 * May be called from another task or a serialized IRQ boundary. If several
 * tasks are waiting, selects one in registration order. Posts coalesce when
 * nobody is waiting. A wake never runs a task synchronously.
 */
bool
cnor_scheduler_signal(cnor_scheduler_t *scheduler, cnor_event_t *event);
#endif
