/**
 * @file
 * @brief Portable synchronous exception validation and disposition.
 */
#ifndef CNOR_EXCEPTION_H
#define CNOR_EXCEPTION_H

#include "cnor/exception/dispatcher.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize one inactive, serialized exception policy.
 * @param[out] dispatcher Writable dispatcher.
 * @param[in] handler Required policy callback.
 * @param[in,out] context Borrowed policy state.
 * @return true for valid input, false otherwise.
 */
cnor_bool_t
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
/**
 * @brief Arm one exact supervisor write-protection recovery.
 * A trusted caller supplies both native instruction addresses; no instruction is decoded.
 * @param[in,out] dispatcher Initialized inactive policy.
 * @param[in] address Expected faulting virtual byte address.
 * @param[in] instruction Exact faulting supervisor instruction.
 * @param[in] continuation Trusted native continuation after the rejected access.
 * @return true after arming a fresh recovery.
 */
cnor_bool_t
cnor_exception_arm_recovery(cnor_exception_dispatcher_t *dispatcher, cnor_uint64_t address,
                            cnor_uint64_t instruction, cnor_uint64_t continuation);

/**
 * @brief Dispatch a synchronous fault and return the permitted continuation.
 * An armed recovery accepts only its exact supervisor protection fault;
 * all other events fail closed. A matching recovery is consumed once.
 * @param[in,out] dispatcher Initialized serialized dispatcher.
 * @param[in] event Valid normalized fault event.
 * @return Nonzero resume address, or zero to stop execution.
 */
cnor_uint64_t
cnor_exception_resume_address(cnor_exception_dispatcher_t *dispatcher,
                              const cnor_exception_event_t *event);

#endif /* CNOR_EXCEPTION_H */
