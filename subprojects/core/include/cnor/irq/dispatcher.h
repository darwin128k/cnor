/**
 * @file
 * @brief Caller-owned interrupt dispatcher.
 */
#ifndef CNOR_IRQ_DISPATCHER_H
#define CNOR_IRQ_DISPATCHER_H

#include "cnor/irq/slot.h"
#include "cnor/irq/complete.h"
#include "cnor/types/size.h"

/**
 * @brief Interrupt registrations and the backend completion callback.
 *
 * A caller owns the slots, synchronizes registration and handles controller
 * masking. No allocation, vector numbers or CPU-specific operations are required.
 */
struct cnor_irq_dispatcher
{
    /**
     * @brief Writable array indexed by controller-local source.
     */
    cnor_irq_slot_t *slots;
    /**
     * @brief Number of available source slots.
     */
    cnor_size_t count;
    /**
     * @brief Required controller completion callback.
     */
    cnor_irq_complete_fn_t complete;
    /**
     * @brief Borrowed controller state.
     */
    void *context;
};

/**
 * @brief Alias for the named dispatcher structure.
 */
typedef struct cnor_irq_dispatcher cnor_irq_dispatcher_t;

#endif /* CNOR_IRQ_DISPATCHER_H */
