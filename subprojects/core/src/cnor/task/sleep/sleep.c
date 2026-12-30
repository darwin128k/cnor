/**
 * @file
 * @brief Convert a monotonic deadline into a task-specific event notification.
 */
#include "cnor/task/sleep.h"
#include "cnor/event.h"
#include "cnor/scheduler.h"
#include "cnor/time/deadline.h"

/**
 * @brief Publish the elapsed sleep notification, without directly dispatching the task.
 * @param[in,out] context Outstanding sleep descriptor.
 * @param[in] now Logical expiration-delivery time.
 */
static void
expired(void *context, uint64_t now)
{
    cnor_sleep_t *sleep = context;
    sleep->fired = now;
    sleep->armed = false;
    sleep->delivered = cnor_scheduler_signal(sleep->scheduler, &sleep->event);
}

bool
cnor_sleep_init(cnor_sleep_t *sleep, cnor_deadline_queue_t *queue, cnor_scheduler_t *scheduler)
{
    if (!sleep || !queue || !scheduler || !cnor_event_init(&sleep->event))
    {
        return false;
    }
    sleep->queue = queue;
    sleep->scheduler = scheduler;
    sleep->armed = false;
    sleep->outstanding = false;
    sleep->delivered = false;
    sleep->started = 0;
    sleep->fired = 0;
    return true;
}

bool
cnor_sleep_arm(cnor_sleep_t *sleep, uint64_t delay)
{
    if (!sleep || sleep->outstanding ||
        !cnor_deadline_schedule(sleep->queue, delay, expired, sleep))
    {
        return false;
    }
    sleep->started = sleep->queue->now;
    sleep->fired = 0;
    sleep->armed = true;
    sleep->outstanding = true;
    sleep->delivered = false;
    return true;
}

bool
cnor_sleep_finish(cnor_sleep_t *sleep)
{
    if (!sleep || !sleep->outstanding || sleep->armed || !sleep->delivered || sleep->event.pending)
    {
        return false;
    }
    sleep->outstanding = false;
    return true;
}

bool
cnor_sleep_cancel(cnor_sleep_t *sleep)
{
    if (!sleep || !sleep->queue || !sleep->scheduler || sleep->queue->dispatching ||
        cnor_scheduler_has_waiter(sleep->scheduler, &sleep->event))
    {
        return false;
    }
    if (sleep->armed && !cnor_deadline_cancel(sleep->queue, expired, sleep))
    {
        return false;
    }
    (void)cnor_event_take(&sleep->event);
    sleep->armed = false;
    sleep->outstanding = false;
    sleep->delivered = false;
    sleep->started = 0;
    sleep->fired = 0;
    return true;
}
