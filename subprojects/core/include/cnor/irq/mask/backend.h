/**
 * @file
 * @brief Replaceable current-CPU interrupt mask operations.
 */
#ifndef CNOR_IRQ_MASK_BACKEND_H
#define CNOR_IRQ_MASK_BACKEND_H

#include "cnor/irq/mask/operation.h"
#include "cnor/irq/mask/enabled.h"

/**
 * @brief Operations for normal maskable interrupt delivery on one CPU.
 */
struct cnor_irq_mask_backend
{
    /**
     * @brief Enable maskable IRQ delivery.
     */
    cnor_irq_mask_fn_t enable;
    /**
     * @brief Disable maskable IRQ delivery.
     */
    cnor_irq_mask_fn_t disable;
    /**
     * @brief Query present delivery state.
     */
    cnor_irq_enabled_fn_t enabled;
};
/**
 * @brief Alias for native IRQ mask operations.
 */
typedef struct cnor_irq_mask_backend cnor_irq_mask_backend_t;

#endif /* CNOR_IRQ_MASK_BACKEND_H */
