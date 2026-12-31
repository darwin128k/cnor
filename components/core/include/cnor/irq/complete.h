/**
 * @file
 * @brief Completion callback for the interrupt-controller backend.
 */
#ifndef CNOR_IRQ_COMPLETE_H
#define CNOR_IRQ_COMPLETE_H

#include "lh/core/numeric/fixed/types.h"

/**
 * @brief Complete service of a delivered interrupt.
 * @param[in,out] context Borrowed controller state.
 * @param[in] source Controller-local source identifier.
 *
 * Only actual controller deliveries may be completed.
 */
typedef void (*cnor_irq_complete_fn_t)(void *context, lh_u32_t source);

#endif /* CNOR_IRQ_COMPLETE_H */
