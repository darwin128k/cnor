/**
 * @file
 * @brief Optional scheduler binding to an exclusive input notification.
 */
#ifndef CNOR_INPUT_WAIT_STATE_H
#define CNOR_INPUT_WAIT_STATE_H

#include "cnor/input/notification.h"
#include "cnor/scheduler.h"

/**
 * @brief Stable per-source waiting state, not part of the input FIFO.
 */
struct cnor_input_wait
{
    /**
     * @brief Borrowed live exclusive readiness interface.
     */
    const cnor_input_notification_t *notification;
    /**
     * @brief Borrowed serialized scheduler.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Sticky event owned by the wait binding.
     */
    cnor_event_t event;
};
/**
 * @brief Alias for a stable optional input wait binding.
 */
typedef struct cnor_input_wait cnor_input_wait_t;

#endif /* CNOR_INPUT_WAIT_STATE_H */
