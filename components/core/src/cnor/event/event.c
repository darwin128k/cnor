/**
 * @file
 * @brief Coalescing binary event implementation.
 */
#include "cnor/event.h"
#include "lh/core/bool.h"

lh_bool_t
cnor_event_init(cnor_event_t *event)
{
    if (!event)
    {
        return lh_bool_false;
    }
    event->pending = lh_bool_false;
    return lh_bool_true;
}

lh_bool_t
cnor_event_post(cnor_event_t *event)
{
    if (!event)
    {
        return lh_bool_false;
    }
    event->pending = lh_bool_true;
    return lh_bool_true;
}

lh_bool_t
cnor_event_take(cnor_event_t *event)
{
    if (!event || !event->pending)
    {
        return lh_bool_false;
    }
    event->pending = lh_bool_false;
    return lh_bool_true;
}
