/**
 * @file
 * @brief Caller-owned cooperative scheduler state.
 */
#ifndef CNOR_SCHEDULER_STATE_H
#define CNOR_SCHEDULER_STATE_H

#include "cnor/task/slot.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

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
    cnor_size_t capacity;
    /**
     * @brief Number of registered slots.
     */
    cnor_size_t count;
    /**
     * @brief Index from which the next scan starts.
     */
    cnor_size_t next;
    /**
     * @brief Whether an execution callback is still on the control path.
     */
    cnor_bool_t busy;
    /**
     * @brief Slot currently executing, valid only while busy.
     */
    cnor_size_t current;
};
/**
 * @brief Alias for cooperative scheduler state.
 */
typedef struct cnor_scheduler cnor_scheduler_t;

#endif /* CNOR_SCHEDULER_STATE_H */
