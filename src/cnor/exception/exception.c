/**
 * @file
 * @brief Validate synchronous exception events and guard policy dispatch.
 */
#include "cnor/exception.h"
#include <stddef.h>

/**
 * @brief Validate the normalized event shape.
 * @param[in] event Borrowed event.
 * @return true for a supported, internally consistent event.
 */
static bool
valid_event(const cnor_exception_event_t *event)
{
    if (!event)
    {
        return false;
    }
    switch (event->kind)
    {
    case CNOR_EXCEPTION_PAGE_FAULT:
        return event->reason >= CNOR_EXCEPTION_NOT_PRESENT &&
               event->reason <= CNOR_EXCEPTION_TRANSLATION_INVALID &&
               event->access >= CNOR_EXCEPTION_ACCESS_READ &&
               event->access <= CNOR_EXCEPTION_ACCESS_UNKNOWN;
    case CNOR_EXCEPTION_BREAKPOINT:
        return event->reason == CNOR_EXCEPTION_REASON_NONE &&
               event->access == CNOR_EXCEPTION_ACCESS_NONE && !event->address;
    default:
        return false;
    }
}

bool
cnor_exception_init(cnor_exception_dispatcher_t *dispatcher, cnor_exception_handler_fn_t handler,
                    void *context)
{
    if (!dispatcher || !handler)
    {
        return false;
    }
    dispatcher->handler = handler;
    dispatcher->context = context;
    dispatcher->dispatching = false;
    return true;
}

cnor_exception_action_t
cnor_exception_dispatch(cnor_exception_dispatcher_t *dispatcher,
                        const cnor_exception_event_t *event)
{
    if (!dispatcher || !dispatcher->handler || dispatcher->dispatching || !valid_event(event))
    {
        return CNOR_EXCEPTION_STOP;
    }
    dispatcher->dispatching = true;
    cnor_exception_action_t action = dispatcher->handler(dispatcher->context, event);
    dispatcher->dispatching = false;
    return action == CNOR_EXCEPTION_RESUME ? CNOR_EXCEPTION_RESUME : CNOR_EXCEPTION_STOP;
}
