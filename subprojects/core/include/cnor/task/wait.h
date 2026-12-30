/**
 * @file
 * @brief Optional task event-wait control.
 */
#ifndef CNOR_TASK_WAIT_H
#define CNOR_TASK_WAIT_H

#include "cnor/event/state.h"
#include "cnor/types/boolean.h"

/**
 * @brief Consume a notification or suspend until the event is signaled.
 * @param[in,out] context Borrowed task backend state.
 * @param[in,out] event Initialized event belonging to the current scheduler.
 * @return true after notification delivery, false on invalid state.
 */
typedef cnor_bool_t (*cnor_task_wait_fn_t)(void *context, cnor_event_t *event);

#endif /* CNOR_TASK_WAIT_H */
