/**
 * @file
 * @brief Optional nonblocking key input independent of scheduling and graphics.
 */
#ifndef CNOR_INPUT_H
#define CNOR_INPUT_H

#include "cnor/input/state.h"
#include "cnor/input/status.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Bind caller-owned storage to a fresh input queue.
 * @param[out] input Writable queue, not concurrently in use.
 * @param[out] slots Writable array kept alive for the lifetime of the queue.
 * @param[in] capacity Nonzero number of event slots.
 * @return true on valid initialization, false without modifying the queue otherwise.
 */
cnor_bool_t
cnor_input_init(cnor_input_t *input, cnor_input_event_t *slots, cnor_size_t capacity);

/**
 * @brief Submit one normalized transition from a trusted backend.
 * Caller serializes producer and consumer, including interrupt access.
 * Full storage discards the queued batch and marks loss; subsequent submissions
 * are rejected until the consumer acknowledges that loss.
 * @param[in,out] input Initialized queue.
 * @param[in] event Readable transition copied during the call.
 * @return true if queued, false for invalid input, overflow or unacknowledged loss.
 */
cnor_bool_t
cnor_input_push(cnor_input_t *input, const cnor_input_event_t *event);

/**
 * @brief Read one transition or acknowledge a loss indication.
 * After loss the consumer must reset its held keys before accepting new events.
 * The queue does not synthesize transitions or promise hardware resynchronization.
 * @param[in,out] input Initialized queue, serialized by caller.
 * @param[out] event Writable result, unchanged unless an event is delivered.
 * @return Delivery, empty, lost or invalid status.
 */
cnor_input_status_t
cnor_input_poll(cnor_input_t *input, cnor_input_event_t *event);
/**
 * @brief Test whether an event or loss indication is available without consuming it.
 * @param[in] input Initialized serialized queue.
 * @return true when readable, false for empty or invalid input.
 */
cnor_bool_t
cnor_input_ready(const cnor_input_t *input);

#endif /* CNOR_INPUT_H */
