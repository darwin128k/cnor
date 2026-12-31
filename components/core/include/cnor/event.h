/**
 * @file
 * @brief Independent sticky binary notification mechanism.
 */
#ifndef CNOR_EVENT_H
#define CNOR_EVENT_H

#include "cnor/event/state.h"
#include "lh/types/boolean.h"

/**
 * @brief Initialize an empty event.
 * @param[out] event Writable event; must have no live waiters.
 * @return true on valid input, false for NULL.
 */
lh_bool_t
cnor_event_init(cnor_event_t *event);

/**
 * @brief Remember one pending notification.
 * @param[in,out] event Initialized event, serialized by caller.
 * @return true on valid input, false for NULL.
 *
 * Multiple posts coalesce. Scheduler-associated events must instead be
 * signaled through the scheduler so a registered waiter can be woken.
 */
lh_bool_t
cnor_event_post(cnor_event_t *event);

/**
 * @brief Consume one pending notification if present.
 * @param[in,out] event Initialized event, serialized by caller.
 * @return true if a notification was consumed, false otherwise.
 *
 * Scheduler-associated events must be consumed through the scheduler.
 */
lh_bool_t
cnor_event_take(cnor_event_t *event);

#endif /* CNOR_EVENT_H */
