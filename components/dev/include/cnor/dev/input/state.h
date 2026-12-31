/**
 * @file
 * @brief Caller-owned serialized input queue.
 */
#ifndef CNOR_DEV_INPUT_STATE_H
#define CNOR_DEV_INPUT_STATE_H

#include "cnor/dev/input/event.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Bounded FIFO state, owned by the input mechanism.
 * Backends and consumers use the public operations rather than changing fields.
 */
struct cnor_dev_input
{
    /**
     * @brief Borrowed writable array of events.
     */
    cnor_dev_input_event_t *slots;
    /**
     * @brief Number of available event slots.
     */
    lh_usize_t capacity;
    /**
     * @brief Index of oldest event.
     */
    lh_usize_t head;
    /**
     * @brief Number of queued events.
     */
    lh_usize_t count;
    /**
     * @brief Sticky indication of lost transitions.
     */
    lh_bool_t lost;
};
/**
 * @brief Alias for the bounded input queue.
 */
typedef struct cnor_dev_input cnor_dev_input_t;

#endif /* CNOR_DEV_INPUT_STATE_H */
