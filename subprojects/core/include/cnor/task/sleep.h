/**
 * @file
 * @brief Composition of independent deadlines and task event waits.
 */
#ifndef CNOR_TASK_SLEEP_H
#define CNOR_TASK_SLEEP_H

#include "cnor/task/sleep/state.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize one idle sleep descriptor.
 * @param[out] sleep Writable sleep state, stable until its alarm is consumed.
 * @param[in,out] queue Borrowed initialized deadline queue.
 * @param[in,out] scheduler Borrowed initialized scheduler.
 * @return true on valid input, false otherwise.
 */
cnor_bool_t
cnor_sleep_init(cnor_sleep_t *sleep, cnor_deadline_queue_t *queue, cnor_scheduler_t *scheduler);

/**
 * @brief Arm a one-shot timed notification.
 * @param[in,out] sleep Initialized idle sleep descriptor.
 * @param[in] delay Nonzero delay in logical ticks.
 * @return true when scheduled, false for invalid, outstanding or full state.
 *
 * Serialize against deadline advancement. Then wait on sleep->event using
 * the scheduler's task wait control. Early expiration remains pending.
 * No external producer may signal this private event.
 */
cnor_bool_t
cnor_sleep_arm(cnor_sleep_t *sleep, cnor_uint64_t delay);

/**
 * @brief Complete a sleep after its private event has been consumed.
 * @param[in,out] sleep Outstanding descriptor, serialized by caller.
 * @return true after verified delivery and consumption, false otherwise.
 *
 * The same descriptor can be armed again only after successful completion.
 */
cnor_bool_t
cnor_sleep_finish(cnor_sleep_t *sleep);

/**
 * @brief Cancel or discard a private notification after its owner is detached.
 * @param[in,out] sleep Initialized sleep descriptor, serialized by caller.
 * @return true after alarm removal and pending-event disposal, including idle state.
 *
 * The owning continuation must not resume; reject if any task still waits
 * on the event. Remove the deadline before releasing its borrowed context.
 * No callback is delivered, and a failed cancellation may be retried.
 */
cnor_bool_t
cnor_sleep_cancel(cnor_sleep_t *sleep);

#endif /* CNOR_TASK_SLEEP_H */
