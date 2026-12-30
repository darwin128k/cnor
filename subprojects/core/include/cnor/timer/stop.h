/**
 * @file
 * @brief Periodic timer stop callback.
 */
#ifndef CNOR_TIMER_STOP_H
#define CNOR_TIMER_STOP_H

/**
 * @brief Stop delivery from an active periodic timer backend.
 * @param[in,out] context Borrowed hardware state.
 */
typedef void (*cnor_timer_stop_fn_t)(void *context);

#endif /* CNOR_TIMER_STOP_H */
