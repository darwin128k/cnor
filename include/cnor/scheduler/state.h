/**
 * @file
 * @brief Caller-owned cooperative scheduler state.
 */
#ifndef CNOR_SCHEDULER_STATE_H
#define CNOR_SCHEDULER_STATE_H
#include <stdbool.h>
#include <stddef.h>
#include "cnor/task/slot.h"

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
    size_t capacity;
    /**
     * @brief Number of registered slots.
     */
    size_t count;
    /**
     * @brief Index from which the next scan starts.
     */
    size_t next;
    /**
     * @brief Whether an execution callback is still on the control path.
     */
    bool busy;
    /**
     * @brief Slot currently executing, valid only while busy.
     */
    size_t current;
};
/**
 * @brief Alias for cooperative scheduler state.
 */
typedef struct cnor_scheduler cnor_scheduler_t;
#endif
