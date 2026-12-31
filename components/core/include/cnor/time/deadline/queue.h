/**
 * @file
 * @brief Bounded deadline queue using a monotonic logical tick count.
 */
#ifndef CNOR_TIME_DEADLINE_QUEUE_H
#define CNOR_TIME_DEADLINE_QUEUE_H

#include "cnor/time/deadline/slot.h"
#include "lh/core/numeric/fixed/types.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Caller-owned deadline queue state.
 */
struct cnor_deadline_queue
{
    /**
     * @brief Current tick count; never wraps.
     */
    lh_u64_t now;
    /**
     * @brief Borrowed writable registration storage.
     */
    cnor_deadline_slot_t *slots;
    /**
     * @brief Number of supplied slots.
     */
    lh_usize_t capacity;
    /**
     * @brief Guard against reentrant queue mutation while callbacks run.
     */
    lh_bool_t dispatching;
};
/**
 * @brief Alias for a monotonic deadline queue.
 */
typedef struct cnor_deadline_queue cnor_deadline_queue_t;

#endif /* CNOR_TIME_DEADLINE_QUEUE_H */
