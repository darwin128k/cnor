/**
 * @file
 * @brief Validate synchronous exception events and guard policy dispatch.
 */
#include "cnor/exception.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/bool.h"

/**
 * @brief Validate the normalized event shape.
 * @param[in] event Borrowed event.
 * @return true for a supported, internally consistent event.
 */
static lh_bool_t
valid_event(const cnor_exception_event_t *event)
{
    if (!event)
    {
        return lh_bool_false;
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
        return lh_bool_false;
    }
}

lh_bool_t
cnor_exception_init(cnor_exception_dispatcher_t *dispatcher, cnor_exception_handler_fn_t handler,
                    void *context)
{
    if (!dispatcher || !handler)
    {
        return lh_bool_false;
    }
    dispatcher->handler = handler;
    dispatcher->context = context;
    dispatcher->dispatching = lh_bool_false;
    dispatcher->recovery.armed = lh_bool_false;
    return lh_bool_true;
}

cnor_exception_action_t
cnor_exception_dispatch(cnor_exception_dispatcher_t *dispatcher,
                        const cnor_exception_event_t *event)
{
    if (!dispatcher || !dispatcher->handler || dispatcher->dispatching || !valid_event(event))
    {
        return CNOR_EXCEPTION_STOP;
    }
    dispatcher->dispatching = lh_bool_true;
    cnor_exception_action_t action = dispatcher->handler(dispatcher->context, event);
    dispatcher->dispatching = lh_bool_false;
    return action == CNOR_EXCEPTION_RESUME ? CNOR_EXCEPTION_RESUME : CNOR_EXCEPTION_STOP;
}

lh_bool_t
cnor_exception_arm_recovery(cnor_exception_dispatcher_t *dispatcher, lh_u64_t address,
                            lh_u64_t instruction, lh_u64_t continuation)
{
    if (!dispatcher || !dispatcher->handler || dispatcher->dispatching ||
        dispatcher->recovery.armed || !instruction || !continuation || instruction == continuation)
    {
        return lh_bool_false;
    }
    dispatcher->recovery.address = address;
    dispatcher->recovery.instruction = instruction;
    dispatcher->recovery.continuation = continuation;
    dispatcher->recovery.armed = lh_bool_true;
    return lh_bool_true;
}

lh_u64_t
cnor_exception_resume_address(cnor_exception_dispatcher_t *dispatcher,
                              const cnor_exception_event_t *event)
{
    if (!dispatcher || dispatcher->dispatching || !valid_event(event) || !event->instruction)
    {
        return 0;
    }
    lh_u64_t continuation = event->instruction;
    if (dispatcher->recovery.armed)
    {
        if (event->kind != CNOR_EXCEPTION_PAGE_FAULT || event->user_mode ||
            event->reason != CNOR_EXCEPTION_PROTECTION ||
            (event->access != CNOR_EXCEPTION_ACCESS_WRITE &&
             event->access != CNOR_EXCEPTION_ACCESS_UNKNOWN) ||
            event->address != dispatcher->recovery.address ||
            event->instruction != dispatcher->recovery.instruction)
        {
            return 0;
        }
        continuation = dispatcher->recovery.continuation;
        dispatcher->recovery.armed = lh_bool_false;
    }
    return cnor_exception_dispatch(dispatcher, event) == CNOR_EXCEPTION_RESUME ? continuation : 0;
}
