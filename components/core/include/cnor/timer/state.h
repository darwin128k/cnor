/**
 * @file
 * @brief Caller-owned periodic timer state.
 */
#ifndef CNOR_TIMER_STATE_H
#define CNOR_TIMER_STATE_H

#include "cnor/timer/backend.h"
#include "cnor/timer/listener.h"
#include "cnor/types/boolean.h"

/**
 * @brief Timer configuration and active listener.
 *
 * Mutations and dispatch must be serialized by the caller, including interrupts.
 */
struct cnor_timer
{
    /**
     * @brief Borrowed backend, valid until the timer is stopped.
     */
    const cnor_timer_backend_t *backend;
    /**
     * @brief Listener for actual hardware deliveries.
     */
    cnor_timer_listener_fn_t listener;
    /**
     * @brief Borrowed listener state.
     */
    void *context;
    /**
     * @brief Whether the configured timer is active.
     */
    cnor_bool_t active;
};

/**
 * @brief Alias for the named timer structure.
 */
typedef struct cnor_timer cnor_timer_t;

#endif /* CNOR_TIMER_STATE_H */
