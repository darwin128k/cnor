/**
 * @file
 * @brief Race-free optional input waiting using the existing scheduler.
 */
#ifndef CNOR_DEV_INPUT_WAIT_H
#define CNOR_DEV_INPUT_WAIT_H

#include "cnor/dev/input/wait/state.h"
#include "lh/core/bool.h"

/**
 * @brief Attach exclusive readiness notifications to a fresh scheduler binding.
 * All operations require one serialized CPU boundary with delivery masked.
 * @param[out] wait Fresh stable storage, live until successful close.
 * @param[in] notification Borrowed readiness provider kept alive until close.
 * @param[in,out] scheduler Initialized scheduler.
 * @return true when exclusively subscribed.
 */
lh_bool_t
cnor_dev_input_wait_init(cnor_dev_input_wait_t *wait,
                         const cnor_dev_input_notification_t *notification,
                         cnor_scheduler_t *scheduler);

/**
 * @brief Check readiness or register the running task without consuming input.
 * A stale notification after a prior poll is discarded before registration.
 * At most one task may wait on this exclusive input binding.
 * @param[in,out] wait Initialized stable binding.
 * @param[in] source Exact source held by the caller's live capability lease.
 * @return Ready, blocked or error; blocked requires immediate backend suspension.
 */
cnor_scheduler_wait_result_t
cnor_dev_input_wait_for(cnor_dev_input_wait_t *wait, const cnor_dev_input_source_t *source);

/**
 * @brief Detach the notification only after every waiter has left.
 * The caller prevents further use of this binding before closing it.
 * Cancellation removes the scheduler registration before terminal cleanup.
 * @param[in,out] wait Initialized binding; already closed is accepted.
 * @return true on successful detach or already closed, false while borrowed.
 */
lh_bool_t
cnor_dev_input_wait_close(cnor_dev_input_wait_t *wait);

#endif /* CNOR_DEV_INPUT_WAIT_H */
