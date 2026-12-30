/**
 * @file
 * @brief One interrupt handler registration.
 */
#ifndef CNOR_IRQ_SLOT_H
#define CNOR_IRQ_SLOT_H

#include "cnor/irq/handler.h"

/**
 * @brief Registered interrupt handler and its context.
 */
struct cnor_irq_slot
{
    /**
     * @brief Handler callback; NULL denotes an unregistered source.
     */
    cnor_irq_handler_fn_t handler;
    /**
     * @brief Borrowed handler state.
     */
    void *context;
};

/**
 * @brief Alias for the named registration structure.
 */
typedef struct cnor_irq_slot cnor_irq_slot_t;

#endif /* CNOR_IRQ_SLOT_H */
