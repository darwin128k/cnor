/**
 * @file
 * @brief Listener for delivered periodic timer events.
 */
#ifndef CNOR_TIMER_LISTENER_H
#define CNOR_TIMER_LISTENER_H

/**
 * @brief Deliver one timer event to a registered listener.
 * @param[in,out] context Borrowed listener state.
 *
 * Invoked in the caller's interrupt context. Must not block or allocate.
 */
typedef void (*cnor_timer_listener_fn_t)(void *context);

#endif /* CNOR_TIMER_LISTENER_H */
