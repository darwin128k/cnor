/**
 * @file
 * @brief Caller-owned serialized input queue.
 */
#ifndef CNOR_INPUT_STATE_H
#define CNOR_INPUT_STATE_H

#include "cnor/input/event.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Bounded FIFO state, owned by the input mechanism.
 * Backends and consumers use the public operations rather than changing fields.
 */
struct cnor_input
{
    /**
     * @brief Borrowed writable array of events.
     */
    cnor_input_event_t *slots;
    /**
     * @brief Number of available event slots.
     */
    cnor_size_t capacity;
    /**
     * @brief Index of oldest event.
     */
    cnor_size_t head;
    /**
     * @brief Number of queued events.
     */
    cnor_size_t count;
    /**
     * @brief Sticky indication of lost transitions.
     */
    cnor_bool_t lost;
};
/**
 * @brief Alias for the bounded input queue.
 */
typedef struct cnor_input cnor_input_t;

#endif /* CNOR_INPUT_STATE_H */
