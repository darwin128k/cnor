/**
 * @file
 * @brief Independent one-shot logical deadline scheduling.
 */
#ifndef CNOR_TIME_DEADLINE_H
#define CNOR_TIME_DEADLINE_H

#include "cnor/time/deadline/queue.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize an empty monotonic deadline queue.
 * @param[out] queue Writable queue.
 * @param[out] slots Writable caller-owned slot storage.
 * @param[in] capacity Nonzero number of slots.
 * @param[in] now Initial monotonic time in ticks.
 * @return true on valid input, false otherwise.
 */
cnor_bool_t
cnor_deadline_init(cnor_deadline_queue_t *queue, cnor_deadline_slot_t *slots, cnor_size_t capacity,
                   cnor_uint64_t now);

/**
 * @brief Register a one-shot callback after a positive logical delay.
 * @param[in,out] queue Initialized serialized queue.
 * @param[in] delay Number of ticks from the current queue time.
 * @param[in] handler Required expiration callback.
 * @param[in,out] context Borrowed callback state until expiration or cancellation.
 * @return true on success, false for overflow, duplicate, busy state or full storage.
 *
 * Callback and context together identify an active registration.
 */
cnor_bool_t
cnor_deadline_schedule(cnor_deadline_queue_t *queue, cnor_uint64_t delay,
                       cnor_deadline_handler_fn_t handler, void *context);

/**
 * @brief Cancel one active registration without invoking its callback.
 * @param[in,out] queue Initialized serialized queue.
 * @param[in] handler Previously registered callback.
 * @param[in,out] context Matching borrowed callback state.
 * @return true on cancellation, false if absent, invalid or dispatching.
 */
cnor_bool_t
cnor_deadline_cancel(cnor_deadline_queue_t *queue, cnor_deadline_handler_fn_t handler,
                     void *context);

/**
 * @brief Advance logical time and deliver expired callbacks exactly once.
 * @param[in,out] queue Initialized serialized queue.
 * @param[in] elapsed Number of newly delivered timer ticks, nonzero.
 * @return true on success, false on overflow, zero or reentrant advance.
 *
 * Deliver by increasing due time and then slot index. Mutating this queue
 * from a callback is rejected. No hardware timer or IRQ is required here.
 */
cnor_bool_t
cnor_deadline_advance(cnor_deadline_queue_t *queue, cnor_uint64_t elapsed);

#endif /* CNOR_TIME_DEADLINE_H */
