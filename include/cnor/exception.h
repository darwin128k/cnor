/**
 * @file
 * @brief Portable synchronous exception validation and disposition.
 */
#ifndef CNOR_EXCEPTION_H
#define CNOR_EXCEPTION_H
#include "cnor/exception/dispatcher.h"

/**
 * @brief Initialize one inactive, serialized exception policy.
 * @param[out] dispatcher Writable dispatcher.
 * @param[in] handler Required policy callback.
 * @param[in,out] context Borrowed policy state.
 * @return true for valid input, false otherwise.
 */
bool
cnor_exception_init(cnor_exception_dispatcher_t *dispatcher, cnor_exception_handler_fn_t handler,
                    void *context);

/**
 * @brief Deliver a normalized synchronous exception to its policy.
 * @param[in,out] dispatcher Initialized dispatcher, serialized on the current CPU.
 * @param[in] event Borrowed exception description.
 * @return RESUME only when the policy explicitly resolves a valid event; otherwise STOP.
 *
 * Exceptions do not use interrupt-controller acknowledgment or EOI.
 */
cnor_exception_action_t
cnor_exception_dispatch(cnor_exception_dispatcher_t *dispatcher,
                        const cnor_exception_event_t *event);
#endif
