/**
 * @file
 * @brief Current-CPU interrupt mask operation.
 */
#ifndef CNOR_IRQ_MASK_OPERATION_H
#define CNOR_IRQ_MASK_OPERATION_H

/**
 * @brief Change delivery state of maskable interrupts on the current CPU.
 */
typedef void (*cnor_irq_mask_fn_t)(void);

#endif /* CNOR_IRQ_MASK_OPERATION_H */
