/**
 * @file
 * @brief Caller-owned cooperative scheduler state.
 */
#ifndef CNOR_SCHEDULER_STATE_H
#define CNOR_SCHEDULER_STATE_H

#include "cnor/task/slot.h"
#include "lh/core/size.h"
#include "lh/core/bool.h"

/**
 * @brief Bounded, serialized round-robin scheduler.
 */
struct cnor_scheduler
{
    /**
     * @brief Borrowed writable registration storage.
     */
    cnor_task_slot_t *slots;
    /**
     * @brief Total slot capacity.
     */
    lh_usize_t capacity;
    /**
     * @brief Number of registered slots.
     */
    lh_usize_t count;
    /**
     * @brief Index from which the next scan starts.
     */
    lh_usize_t next;
    /**
     * @brief Whether an execution callback is still on the control path.
     */
    lh_bool_t busy;
    /**
     * @brief Slot currently executing, valid only while busy.
     */
    lh_usize_t current;
};
/**
 * @brief Alias for cooperative scheduler state.
 */
typedef struct cnor_scheduler cnor_scheduler_t;

#endif /* CNOR_SCHEDULER_STATE_H */
