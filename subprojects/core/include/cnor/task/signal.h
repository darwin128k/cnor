/**
 * @file
 * @brief Optional task event-signal control.
 */
#ifndef CNOR_TASK_SIGNAL_H
#define CNOR_TASK_SIGNAL_H

#include "cnor/event/state.h"
#include "cnor/types/boolean.h"

/**
 * @brief Deliver to a waiting task or preserve a notification for a future waiter.
 * @param[in,out] context Borrowed task backend state.
 * @param[in,out] event Initialized event belonging to the current scheduler.
 * @return true when the notification is delivered or remembered.
 */
typedef cnor_bool_t (*cnor_task_signal_fn_t)(void *context, cnor_event_t *event);

#endif /* CNOR_TASK_SIGNAL_H */
