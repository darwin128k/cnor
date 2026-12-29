/**
 * @file
 * @brief Coalescing binary event implementation.
 */
#include "cnor/event.h"

bool
cnor_event_init(cnor_event_t *event)
{
    if (!event)
    {
        return false;
    }
    event->pending = false;
    return true;
}

bool
cnor_event_post(cnor_event_t *event)
{
    if (!event)
    {
        return false;
    }
    event->pending = true;
    return true;
}

bool
cnor_event_take(cnor_event_t *event)
{
    if (!event || !event->pending)
    {
        return false;
    }
    event->pending = false;
    return true;
}
