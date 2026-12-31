/**
 * @file
 * @brief Coalescing binary event implementation.
 */
#include "cnor/event.h"
#include "cnor/types/boolean.h"

cnor_bool_t
cnor_event_init(cnor_event_t *event)
{
    if (!event)
    {
        return CNOR_FALSE;
    }
    event->pending = CNOR_FALSE;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_event_post(cnor_event_t *event)
{
    if (!event)
    {
        return CNOR_FALSE;
    }
    event->pending = CNOR_TRUE;
    return CNOR_TRUE;
}

cnor_bool_t
cnor_event_take(cnor_event_t *event)
{
    if (!event || !event->pending)
    {
        return CNOR_FALSE;
    }
    event->pending = CNOR_FALSE;
    return CNOR_TRUE;
}
