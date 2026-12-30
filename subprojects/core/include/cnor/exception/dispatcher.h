/**
 * @file
 * @brief Caller-owned synchronous exception dispatcher.
 */
#ifndef CNOR_EXCEPTION_DISPATCHER_H
#define CNOR_EXCEPTION_DISPATCHER_H

#include "cnor/exception/handler.h"
#include "cnor/exception/recovery.h"
#include "cnor/types/boolean.h"

/**
 * @brief One serialized exception policy.
 */
struct cnor_exception_dispatcher
{
    /**
     * @brief Required policy callback.
     */
    cnor_exception_handler_fn_t handler;
    /**
     * @brief Borrowed policy state.
     */
    void *context;
    /**
     * @brief Guard against nested policy evaluation.
     */
    cnor_bool_t dispatching;
    /**
     * @brief Optional one-shot supervisor fault recovery.
     */
    cnor_exception_recovery_t recovery;
};
/**
 * @brief Alias for exception dispatcher state.
 */
typedef struct cnor_exception_dispatcher cnor_exception_dispatcher_t;

#endif /* CNOR_EXCEPTION_DISPATCHER_H */
