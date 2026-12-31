/**
 * @file
 * @brief Portable interrupt registration and dispatch operations.
 */
#ifndef CNOR_IRQ_H
#define CNOR_IRQ_H

#include "cnor/irq/dispatcher.h"
#include "cnor/types/numeric.h"
#include "cnor/types/size.h"
#include "cnor/types/boolean.h"

/**
 * @brief Initialize an empty interrupt dispatcher.
 * @param[out] dispatcher Writable dispatcher.
 * @param[out] slots Writable source table of count elements.
 * @param[in] count Number of source slots.
 * @param[in] complete Required hardware completion callback.
 * @param[in,out] context Borrowed controller state.
 * @return true on success, false for invalid input.
 *
 * Call before interrupts can be delivered.
 */
cnor_bool_t
cnor_irq_init(cnor_irq_dispatcher_t *dispatcher, cnor_irq_slot_t *slots, cnor_size_t count,
              cnor_irq_complete_fn_t complete, void *context);

/**
 * @brief Register an unused interrupt source.
 * @param[in,out] dispatcher Initialized dispatcher.
 * @param[in] source Source identifier within the table.
 * @param[in] handler Required interrupt callback.
 * @param[in,out] context Borrowed handler state.
 * @return true on success, false for an invalid or occupied source.
 *
 * Deliveries must be masked while changing a registration.
 */
cnor_bool_t
cnor_irq_bind(cnor_irq_dispatcher_t *dispatcher, cnor_uint32_t source,
              cnor_irq_handler_fn_t handler, void *context);

/**
 * @brief Remove an interrupt registration.
 * @param[in,out] dispatcher Initialized dispatcher.
 * @param[in] source Source identifier within the table.
 * @return true if a registration was removed, false otherwise.
 *
 * Deliveries must be masked while changing a registration.
 */
cnor_bool_t
cnor_irq_unbind(cnor_irq_dispatcher_t *dispatcher, cnor_uint32_t source);

/**
 * @brief Dispatch one actual controller delivery and complete it afterward.
 * @param[in,out] dispatcher Initialized dispatcher.
 * @param[in] source Delivered source identifier within the table.
 * @return true if a handler ran, false if no handler ran or input was invalid.
 *
 * Valid unbound deliveries are still completed; out-of-range sources are not.
 * Controller-specific spurious interrupts must be filtered by the adapter.
 */
cnor_bool_t
cnor_irq_dispatch(cnor_irq_dispatcher_t *dispatcher, cnor_uint32_t source);

#endif /* CNOR_IRQ_H */
