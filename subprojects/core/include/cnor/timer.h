/**
 * @file
 * @brief Portable periodic timer lifecycle.
 */
#ifndef CNOR_TIMER_H
#define CNOR_TIMER_H

#include "cnor/timer/state.h"
#include "cnor/types/numeric.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize an inactive timer.
 * @param[out] timer Writable timer state.
 * @param[in] backend Borrowed backend with both required callbacks.
 * @return true for valid input, false otherwise.
 */
cnor_bool_t
cnor_timer_init(cnor_timer_t *timer, const cnor_timer_backend_t *backend);

/**
 * @brief Program an inactive timer and install a listener.
 * @param[in,out] timer Initialized inactive timer.
 * @param[in] frequency_hz Requested nonzero frequency in hertz.
 * @param[in] listener Required delivery callback.
 * @param[in,out] context Borrowed listener state.
 * @return true on success, false on invalid input or backend failure.
 *
 * Deliveries must remain masked until initialization finishes.
 */
cnor_bool_t
cnor_timer_start(cnor_timer_t *timer, cnor_uint32_t frequency_hz, cnor_timer_listener_fn_t listener,
                 void *context);

/**
 * @brief Stop an active timer and clear its listener.
 * @param[in,out] timer Initialized timer; NULL or inactive means no action.
 *
 * Deliveries must be masked before calling.
 */
void
cnor_timer_stop(cnor_timer_t *timer);

/**
 * @brief Notify the active listener of an actual timer delivery.
 * @param[in,out] timer Initialized timer.
 * @return true if an active listener ran, false otherwise.
 */
cnor_bool_t
cnor_timer_notify(cnor_timer_t *timer);

#endif /* CNOR_TIMER_H */
