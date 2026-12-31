/**
 * @file
 * @brief Callback for an expired one-shot deadline.
 */
#ifndef CNOR_TIME_DEADLINE_HANDLER_H
#define CNOR_TIME_DEADLINE_HANDLER_H

#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Notify one expired deadline.
 * @param[in,out] context Borrowed callback state.
 * @param[in] now Current logical time in delivered timer ticks.
 *
 * The callback must not reenter or mutate its deadline queue.
 */
typedef void (*cnor_deadline_handler_fn_t)(void *context, lh_u64_t now);

#endif /* CNOR_TIME_DEADLINE_HANDLER_H */
