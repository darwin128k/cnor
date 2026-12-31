/**
 * @file
 * @brief Synchronous exception policy callback.
 */
#ifndef CNOR_EXCEPTION_HANDLER_H
#define CNOR_EXCEPTION_HANDLER_H

#include "cnor/exception/event.h"
#include "cnor/exception/action.h"

/**
 * @brief Resolve a normalized exception or request termination.
 * @param[in,out] context Borrowed policy state.
 * @param[in] event Readable event, valid only during the call.
 * @return Explicit stop or resume disposition.
 *
 * The callback must not block, recurse into the dispatcher or retain the event.
 */
typedef cnor_exception_action_t (*cnor_exception_handler_fn_t)(void *context,
                                                               const cnor_exception_event_t *event);

#endif /* CNOR_EXCEPTION_HANDLER_H */
