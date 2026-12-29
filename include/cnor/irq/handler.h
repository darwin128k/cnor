/**
 * @file
 * @brief Callback contract for interrupt sources.
 */
#ifndef CNOR_IRQ_HANDLER_H
#define CNOR_IRQ_HANDLER_H
#include <stdint.h>

/**
 * @brief Deliver a hardware interrupt source to a registered handler.
 * @param[in,out] context Borrowed handler state.
 * @param[in] source Controller-local source identifier.
 *
 * The handler executes in interrupt context. It must not block or allocate.
 */
typedef void (*cnor_irq_handler_fn_t)(void *context, uint32_t source);
#endif
