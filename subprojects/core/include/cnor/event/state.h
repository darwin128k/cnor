/**
 * @file
 * @brief State of a coalescing binary notification.
 */
#ifndef CNOR_EVENT_STATE_H
#define CNOR_EVENT_STATE_H

#include "cnor/types/boolean.h"

/**
 * @brief Caller-owned binary event; pending notifications coalesce.
 *
 * Once associated with a scheduler, use its serialized wait/signal operations.
 */
struct cnor_event
{
    /**
     * @brief Whether one unconsumed notification is pending.
     */
    cnor_bool_t pending;
};
/**
 * @brief Alias for binary event state.
 */
typedef struct cnor_event cnor_event_t;

#endif /* CNOR_EVENT_STATE_H */
