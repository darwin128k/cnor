/**
 * @file
 * @brief State of one task-owned timed notification.
 */
#ifndef CNOR_TASK_SLEEP_STATE_H
#define CNOR_TASK_SLEEP_STATE_H
#include "cnor/event/state.h"
#include "cnor/scheduler/state.h"
#include "cnor/time/deadline/queue.h"

/**
 * @brief One outstanding sleep backed by a deadline and a sticky event.
 */
struct cnor_sleep
{
    /**
     * @brief Borrowed serialized deadline queue.
     */
    cnor_deadline_queue_t *queue;
    /**
     * @brief Borrowed scheduler receiving the notification.
     */
    cnor_scheduler_t *scheduler;
    /**
     * @brief Private event consumed only by this sleep's owner.
     */
    cnor_event_t event;
    /**
     * @brief Whether an alarm is still registered in the deadline queue.
     */
    bool armed;
    /**
     * @brief Whether a sleep has not yet been consumed and finished.
     */
    bool outstanding;
    /**
     * @brief Whether expiration successfully signaled the scheduler.
     */
    bool delivered;
    /**
     * @brief Logical time at registration.
     */
    uint64_t started;
    /**
     * @brief Logical time when the notification was delivered.
     */
    uint64_t fired;
};
/**
 * @brief Alias for task-owned sleep state.
 */
typedef struct cnor_sleep cnor_sleep_t;
#endif
