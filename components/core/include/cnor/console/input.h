/**
 * @file
 * @brief Optional bounded byte queue between a serial interrupt and its reader.
 */
#ifndef CNOR_CONSOLE_INPUT_H
#define CNOR_CONSOLE_INPUT_H

#include "cnor/console/input/state.h"
#include "cnor/console/reader/status.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Bind caller-owned storage to a fresh queue.
 * @param[out] input Writable queue, not concurrently in use.
 * @param[out] slots Writable storage kept alive for the lifetime of the queue.
 * @param[in] capacity Nonzero storage size in bytes.
 * @return true on valid initialization, false without modifying the queue otherwise.
 */
lh_bool_t
cnor_console_input_init(cnor_console_input_t *input, char *slots, lh_usize_t capacity);

/**
 * @brief Submit one received byte from a trusted backend.
 * @param[in,out] input Initialized queue.
 * @param[in] byte Received byte, of any value.
 * @return true if queued, false for invalid input, a full queue or an unread loss.
 *
 * The caller serializes producer and consumer, including interrupt access.
 * A full queue keeps its bytes and marks a loss. Further bytes are refused
 * until the consumer has seen that loss, so the gap stays in its place.
 */
lh_bool_t
cnor_console_input_push(cnor_console_input_t *input, char byte);

/**
 * @brief Record that the hardware lost or damaged input after the queued bytes.
 * @param[in,out] input Initialized queue, serialized by the caller.
 * @return true when the loss is recorded, false for invalid input.
 */
lh_bool_t
cnor_console_input_lose(cnor_console_input_t *input);

/**
 * @brief Test whether a read would deliver bytes or a loss, without consuming them.
 * @param[in] input Initialized serialized queue.
 * @return true when readable, false for empty or invalid input.
 */
lh_bool_t
cnor_console_input_ready(const cnor_console_input_t *input);

/**
 * @brief Take queued bytes, or acknowledge a loss after the last of them.
 * @param[in,out] input Initialized queue, serialized by the caller.
 * @param[out] data Writable buffer of capacity bytes; not terminated.
 * @param[in] capacity Nonzero buffer size in bytes.
 * @param[out] size Number of delivered bytes; zero unless the result is DATA.
 * @return DATA, EMPTY, LOST once for every loss, or INVALID.
 */
cnor_console_reader_status_t
cnor_console_input_read(cnor_console_input_t *input, char *data, lh_usize_t capacity,
                        lh_usize_t *size);

#endif /* CNOR_CONSOLE_INPUT_H */
