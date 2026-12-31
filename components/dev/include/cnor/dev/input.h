/**
 * @file
 * @brief Optional nonblocking key input independent of scheduling and graphics.
 */
#ifndef CNOR_DEV_INPUT_H
#define CNOR_DEV_INPUT_H

#include "cnor/dev/input/state.h"
#include "cnor/dev/input/status.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Bind caller-owned storage to a fresh input queue.
 * @param[out] input Writable queue, not concurrently in use.
 * @param[out] slots Writable array kept alive for the lifetime of the queue.
 * @param[in] capacity Nonzero number of event slots.
 * @return true on valid initialization, false without modifying the queue otherwise.
 */
lh_bool_t
cnor_dev_input_init(cnor_dev_input_t *input, cnor_dev_input_event_t *slots, lh_usize_t capacity);

/**
 * @brief Submit one normalized transition from a trusted backend.
 * Caller serializes producer and consumer, including interrupt access.
 * Full storage discards the queued batch and marks loss; subsequent submissions
 * are rejected until the consumer acknowledges that loss.
 * @param[in,out] input Initialized queue.
 * @param[in] event Readable transition copied during the call.
 * @return true if queued, false for invalid input, overflow or unacknowledged loss.
 */
lh_bool_t
cnor_dev_input_push(cnor_dev_input_t *input, const cnor_dev_input_event_t *event);

/**
 * @brief Read one transition or acknowledge a loss indication.
 * After loss the consumer must reset its held keys before accepting new events.
 * The queue does not synthesize transitions or promise hardware resynchronization.
 * @param[in,out] input Initialized queue, serialized by caller.
 * @param[out] event Writable result, unchanged unless an event is delivered.
 * @return Delivery, empty, lost or invalid status.
 */
cnor_dev_input_status_t
cnor_dev_input_poll(cnor_dev_input_t *input, cnor_dev_input_event_t *event);
/**
 * @brief Test whether an event or loss indication is available without consuming it.
 * @param[in] input Initialized serialized queue.
 * @return true when readable, false for empty or invalid input.
 */
lh_bool_t
cnor_dev_input_ready(const cnor_dev_input_t *input);

#endif /* CNOR_DEV_INPUT_H */
