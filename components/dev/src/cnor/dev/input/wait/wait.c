/**
 * @file
 * @brief Compose optional input readiness with sticky scheduler notification.
 */
#include "cnor/dev/input/wait.h"
#include "cnor/event.h"
#include "lh/core/bool.h"
#include "lh/core/null.h"

/**
 * @brief Wake one waiting task if data or an explicit loss is readable.
 * @param[in,out] context Stable subscribed wait binding.
 */
static void
notify(void *context)
{
    cnor_dev_input_wait_t *wait = context;
    if (wait->notification && wait->notification->ready(wait->notification->context))
    {
        (void)cnor_scheduler_signal(wait->scheduler, &wait->event);
    }
}

lh_bool_t
cnor_dev_input_wait_init(cnor_dev_input_wait_t *wait,
                         const cnor_dev_input_notification_t *notification,
                         cnor_scheduler_t *scheduler)
{
    if (!wait || !notification || !notification->source || !notification->source->poll ||
        !notification->ready || !notification->attach || !notification->detach || !scheduler)
    {
        return lh_bool_false;
    }
    wait->notification = notification;
    wait->scheduler = scheduler;
    (void)cnor_event_init(&wait->event);
    if (!notification->attach(notification->context, notify, wait))
    {
        wait->notification = lh_null;
        wait->scheduler = lh_null;
        return lh_bool_false;
    }
    return lh_bool_true;
}

cnor_scheduler_wait_result_t
cnor_dev_input_wait_for(cnor_dev_input_wait_t *wait, const cnor_dev_input_source_t *source)
{
    if (!wait || !wait->notification || !source || wait->notification->source != source ||
        cnor_scheduler_has_waiter(wait->scheduler, &wait->event))
    {
        return CNOR_WAIT_ERROR;
    }
    if (wait->notification->ready(wait->notification->context))
    {
        return CNOR_WAIT_READY;
    }
    /* A prior delivered notification may outlive the event already consumed. */
    cnor_scheduler_wait_result_t result = cnor_scheduler_wait(wait->scheduler, &wait->event);
    if (result == CNOR_WAIT_READY)
    {
        result = cnor_scheduler_wait(wait->scheduler, &wait->event);
    }
    return result;
}

lh_bool_t
cnor_dev_input_wait_close(cnor_dev_input_wait_t *wait)
{
    if (!wait)
    {
        return lh_bool_false;
    }
    if (!wait->notification)
    {
        return lh_bool_true;
    }
    if (cnor_scheduler_has_waiter(wait->scheduler, &wait->event) ||
        !wait->notification->detach(wait->notification->context, notify, wait))
    {
        return lh_bool_false;
    }
    (void)cnor_event_take(&wait->event);
    wait->notification = lh_null;
    wait->scheduler = lh_null;
    return lh_bool_true;
}
