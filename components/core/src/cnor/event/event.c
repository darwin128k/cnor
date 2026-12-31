/**
 * @file
 * @brief Coalescing binary event implementation.
 */
#include "cnor/event.h"
#include "lh/types/boolean.h"

lh_bool_t
cnor_event_init(cnor_event_t *event)
{
    if (!event)
    {
        return LH_FALSE;
    }
    event->pending = LH_FALSE;
    return LH_TRUE;
}

lh_bool_t
cnor_event_post(cnor_event_t *event)
{
    if (!event)
    {
        return LH_FALSE;
    }
    event->pending = LH_TRUE;
    return LH_TRUE;
}

lh_bool_t
cnor_event_take(cnor_event_t *event)
{
    if (!event || !event->pending)
    {
        return LH_FALSE;
    }
    event->pending = LH_FALSE;
    return LH_TRUE;
}
